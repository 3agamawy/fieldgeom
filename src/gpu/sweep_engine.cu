// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// fieldgeom/gpu/sweep_engine.h with CUDA.
#include <cuda.h>
#include <cuda_runtime.h>

#include <algorithm>
#include <chrono>
#include <string>

#include "fieldgeom/gpu/sweep_engine.h"

namespace fg::gpu {
namespace {

using sweep::f32::Answer;
using sweep::f32::Query;
using sweep::f32::View;
using Clock = std::chrono::steady_clock;

__global__ void ask_sweep(View v, const Query* queries, Answer* out, unsigned n) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) {
    out[i] = sweep::f32::answer(v, queries[i], false);
  }
}

// The words of brick_engine.cu, which short_of_memory() knows.
const char* const kUsedUp = "the bytes allowed on the graphics card are used up";

class Engine final : public SweepEngine {
 public:
  Engine(int device, std::size_t limit) : device_(device), limit_(limit) {}
  ~Engine() override {
    if (cudaSetDevice(device_) == cudaSuccess) {
      cudaDeviceSynchronize();
      for (void* p : {stages_, moves_, nodes_, entries_, queries_, answers_}) {
        if (p != nullptr) cudaFree(p);
      }
    }
  }

  bool load(const sweep::Packed& packed, std::string& why) {
    bytes_ = packed.bytes();
    if (bytes_ > limit_) {
      why = kUsedUp;
      return false;
    }
    cudaError_t e = cudaSetDevice(device_);
    const auto put = [&](void*& on_card, const void* from, std::size_t bytes) {
      if (e == cudaSuccess && bytes > 0) e = cudaMalloc(&on_card, bytes);
      if (e == cudaSuccess && bytes > 0)
        e = cudaMemcpy(on_card, from, bytes, cudaMemcpyHostToDevice);
    };
    put(stages_, packed.stages().data(), packed.stages().size_bytes());
    put(moves_, packed.moves().data(), packed.moves().size_bytes());
    put(nodes_, packed.nodes().data(), packed.nodes().size_bytes());
    put(entries_, packed.entries().data(), packed.entries().size_bytes());
    if (e != cudaSuccess) {
      why = cudaGetErrorString(e);
      return false;
    }
    view_ = packed.view();
    view_.stages = static_cast<const sweep::f32::Stage*>(stages_);
    view_.moves = static_cast<const sweep::f32::Move*>(moves_);
    view_.nodes = static_cast<const sweep::f32::Node*>(nodes_);
    view_.entries = static_cast<const sweep::f32::Entry*>(entries_);
    return true;
  }

  std::size_t bytes() const override { return bytes_; }
  double seconds() const override { return seconds_; }

  bool answer(std::span<const Query> queries, std::span<Answer> out, std::string& why) override {
    seconds_ = 0.0;
    if (queries.size() != out.size()) {
      why = "the two lists are not of one length";
      return false;
    }
    const std::size_t n = queries.size();
    if (n == 0) {
      return true;
    }
    if (limit_ != kNoLimit && (limit_ - bytes_) / kBytesAQuery < n) {
      why = kUsedUp;
      return false;
    }
    cudaError_t e = cudaSetDevice(device_);
    if (e == cudaSuccess && n > room_) {
      for (void** p : {&queries_, &answers_}) {
        if (*p != nullptr) cudaFree(*p);
        *p = nullptr;
      }
      room_ = 0;
      e = cudaMalloc(&queries_, n * sizeof(Query));
      if (e == cudaSuccess) e = cudaMalloc(&answers_, n * sizeof(Answer));
      if (e == cudaSuccess) room_ = n;
    }
    if (e == cudaSuccess) {
      e = cudaMemcpy(queries_, queries.data(), n * sizeof(Query), cudaMemcpyHostToDevice);
    }
    // Windows stops a GPU that is busy for two seconds, and how long a query takes cannot be
    // told beforehand: the portions follow what the last one took.
    const Clock::time_point start = Clock::now();
    for (std::size_t at = 0; at < n && e == cudaSuccess;) {
      const std::size_t count = std::min(portion_, n - at);
      const Clock::time_point from = Clock::now();
      ask_sweep<<<static_cast<unsigned>((count + 127) / 128), 128>>>(
          view_, static_cast<const Query*>(queries_) + at, static_cast<Answer*>(answers_) + at,
          static_cast<unsigned>(count));
      e = cudaGetLastError();
      if (e == cudaSuccess) e = cudaDeviceSynchronize();
      const double took = std::chrono::duration<double>(Clock::now() - from).count();
      if (took < 0.05) {
        portion_ = std::min<std::size_t>(portion_ * 2, std::size_t{1} << 22);
      } else if (took > 0.3) {
        portion_ = std::max<std::size_t>(portion_ / 4, 64);
      }
      at += count;
    }
    seconds_ = std::chrono::duration<double>(Clock::now() - start).count();
    if (e == cudaSuccess) {
      e = cudaMemcpy(out.data(), answers_, n * sizeof(Answer), cudaMemcpyDeviceToHost);
    }
    if (e != cudaSuccess) {
      why = cudaGetErrorString(e);
      return false;
    }
    return true;
  }

 private:
  int device_;
  std::size_t limit_;
  std::size_t bytes_ = 0;
  std::size_t room_ = 0;       // queries the two lists below can hold
  std::size_t portion_ = 256;  // queries of one run on the GPU
  double seconds_ = 0.0;
  View view_;
  void* stages_ = nullptr;
  void* moves_ = nullptr;
  void* nodes_ = nullptr;
  void* entries_ = nullptr;
  void* queries_ = nullptr;
  void* answers_ = nullptr;
};

}  // namespace

std::unique_ptr<SweepEngine> SweepEngine::create(const sweep::Packed& packed, std::string& why,
                                                 int device, std::size_t limit) {
  if (device < 0 || device >= devices()) {
    why = devices() == 0 ? "no graphics card that runs CUDA was found"
                         : "there is no graphics card number " + std::to_string(device);
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(device, limit);
  if (!engine->load(packed, why)) {
    return nullptr;
  }
  return engine;
}

}  // namespace fg::gpu
