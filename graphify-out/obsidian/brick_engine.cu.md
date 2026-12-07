---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 214"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# brick_engine.cu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/gpu/brick_engine.cu](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu) · 138 lines

Recent commits:

- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```text
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks on the graphics card. Everything that decides an answer is in brick_kernel.h.
```

> [!abstract]- Full source (138 lines)
> ```text
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The bricks on the graphics card. Everything that decides an answer is in brick_kernel.h.
> #include <cuda_runtime.h>
>
> #include <algorithm>
> #include <chrono>
>
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::gpu {
> namespace {
>
> using brep::brick::Answer;
> using brep::brick::Cell;
> using brep::brick::View;
>
> __global__ void run(View view, const double* points, Answer* out, unsigned count) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < count) {
>     out[i] = brep::brick::lookup(view, points[3 * i], points[3 * i + 1], points[3 * i + 2]);
>   }
> }
>
> // Remembers the first call that failed.
> struct Check {
>   cudaError_t first = cudaSuccess;
>   bool ok() const { return first == cudaSuccess; }
>   void operator()(cudaError_t e) {
>     if (ok()) {
>       first = e;
>     }
>   }
> };
>
> class Engine final : public BrickEngine {
>  public:
>   ~Engine() override {
>     for (void* p : {static_cast<void*>(grid_), static_cast<void*>(nodes_),
>                     static_cast<void*>(cells_), static_cast<void*>(words_),
>                     static_cast<void*>(points_), static_cast<void*>(answers_)}) {
>       cudaFree(p);
>     }
>   }
>
>   bool load(const brep::Bricks& b, std::string& why) {
>     Check check;
>     cudaDeviceProp device{};
>     check(cudaGetDeviceProperties(&device, 0));
>     name_ = device.name;
>     copy(check, grid_, b.grid);
>     copy(check, nodes_, b.nodes);
>     copy(check, cells_, b.cells);
>     copy(check, words_, b.words);
>     check(cudaMalloc(&points_, kBatch * sizeof(Vec3)));
>     check(cudaMalloc(&answers_, kBatch * sizeof(Answer)));
>     view_ = b.view();
>     view_.grid = grid_;
>     view_.nodes = nodes_;
>     view_.cells = cells_;
>     view_.words = words_;
>     why = check.ok() ? "" : cudaGetErrorString(check.first);
>     return check.ok();
>   }
>
>   std::string device() const override { return name_; }
>
>   bool evaluate(std::span<const Vec3> points, std::span<Answer> out, BrickTimes& times,
>                 std::string& why) override {
>     using Clock = std::chrono::steady_clock;
>     const auto since = [](Clock::time_point from) {
>       return std::chrono::duration<double>(Clock::now() - from).count();
>     };
>     const Clock::time_point start = Clock::now();
>     Check check;
>     times = {};
>     const std::size_t n = std::min(points.size(), out.size());
>     for (std::size_t at = 0; at < n && check.ok(); at += kBatch) {
>       const std::size_t count = std::min(kBatch, n - at);
>       check(cudaMemcpy(points_, points.data() + at, count * sizeof(Vec3), cudaMemcpyHostToDevice));
>       check(cudaDeviceSynchronize());
>       const Clock::time_point kernel = Clock::now();
>       run<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
>           view_, reinterpret_cast<const double*>(points_), answers_, static_cast<unsigned>(count));
>       check(cudaGetLastError());
>       check(cudaDeviceSynchronize());
>       times.kernel += since(kernel);
>       check(cudaMemcpy(out.data() + at, answers_, count * sizeof(Answer), cudaMemcpyDeviceToHost));
>     }
>     times.total = since(start);
>     why = check.ok() ? "" : cudaGetErrorString(check.first);
>     return check.ok();
>   }
>
>  private:
>   static constexpr std::size_t kBatch = std::size_t{1} << 22;
>
>   template <class T>
>   static void copy(Check& check, T*& to, const std::vector<T>& from) {
>     const std::size_t bytes = std::max<std::size_t>(1, from.size()) * sizeof(T);
>     check(cudaMalloc(&to, bytes));
>     if (check.ok() && !from.empty()) {
>       check(cudaMemcpy(to, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice));
>     }
>   }
>
>   std::string name_;
>   View view_{};
>   std::uint32_t* grid_ = nullptr;
>   std::uint32_t* nodes_ = nullptr;
>   Cell* cells_ = nullptr;
>   float* words_ = nullptr;
>   Vec3* points_ = nullptr;
>   Answer* answers_ = nullptr;
> };
>
> }  // namespace
>
> std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why) {
>   int devices = 0;
>   if (cudaGetDeviceCount(&devices) != cudaSuccess || devices == 0) {
>     why = "no graphics card that runs CUDA was found";
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>();
>   if (!engine->load(bricks, why)) {
>     return nullptr;
>   }
>   return engine;
> }
>
> void* pinned(std::size_t bytes) {
>   void* p = nullptr;
>   return cudaMallocHost(&p, bytes) == cudaSuccess ? p : nullptr;
> }
> void unpin(void* memory) { cudaFreeHost(memory); }
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[BrickEnginecreate()]] - `contains` [EXTRACTED]
- [[Check]] - `contains` [EXTRACTED]
- [[Engine]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cuda_runtime]] - `imports` [EXTRACTED]
- [[pinned()_1]] - `contains` [EXTRACTED]
- [[run()_4]] - `contains` [EXTRACTED]
- [[unpin()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214