---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# brick_engine.cu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/gpu/brick_engine.cu](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu) · 311 lines

Recent commits:

- 2026-12-07 · `91951d36` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```text
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks on the graphics card: building them and asking them. Everything that decides an
// answer is in brick_kernel.h, brick_parts.h and brick_tree.h.
```

> [!abstract]- Full source (311 lines)
> ```text
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The bricks on the graphics card: building them and asking them. Everything that decides an
> // answer is in brick_kernel.h, brick_parts.h and brick_tree.h.
> #include <cuda_runtime.h>
>
> #include <algorithm>
> #include <chrono>
> #include <map>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::gpu {
>
> using brep::brick::Answer;
> using brep::brick::Cell;
> using brep::brick::View;
> using Clock = std::chrono::steady_clock;
>
> inline double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> template <class F>
> __global__ void step(F f, unsigned n) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < n) {
>     f(i);
>   }
> }
>
> // Runs the steps of brick_tree.h on the graphics card. Remembers the first thing that failed, and
> // does nothing after it.
> class OnCard {
>  public:
>   template <class T>
>   class Array {
>    public:
>     explicit Array(OnCard& run) : run_(&run) {}
>     Array(const Array&) = delete;
>     Array& operator=(const Array&) = delete;
>     ~Array() { run_->give_back(data_, room_ * sizeof(T)); }
>     T* data() { return data_; }
>     const T* data() const { return data_; }
>     std::size_t room() const { return room_; }
>     T* resize(std::size_t n) {
>       if (n > room_) {
>         run_->give_back(data_, room_ * sizeof(T));
>         data_ = nullptr;
>         room_ = 0;
>         take(n, n);
>       }
>       return data_;
>     }
>     // Keeps what is there.
>     T* grow(std::size_t n) {
>       if (n > room_) {
>         T* old = data_;
>         const std::size_t had = room_;
>         take(had == 0 ? n : std::max(n, had + had / 2), n);
>         if (old != nullptr && run_->ok()) {
>           run_->check(cudaMemcpy(data_, old, had * sizeof(T), cudaMemcpyDeviceToDevice));
>         }
>         run_->give_back(old, had * sizeof(T));
>       }
>       return data_;
>     }
>
>    private:
>     void take(std::size_t want, std::size_t need) {
>       std::size_t bytes = want * sizeof(T);
>       data_ = static_cast<T*>(run_->take(bytes, need * sizeof(T)));
>       room_ = data_ == nullptr ? 0 : bytes / sizeof(T);
>     }
>     OnCard* run_;
>     T* data_ = nullptr;
>     std::size_t room_ = 0;
>   };
>
>   OnCard() = default;
>   OnCard(const OnCard&) = delete;
>   OnCard& operator=(const OnCard&) = delete;
>   ~OnCard() { empty(); }
>
>   template <class F>
>   void operator()(unsigned n, const F& f) {
>     if (n != 0 && ok()) {
>       step<<<(n + 255U) / 256U, 256>>>(f, n);
>       check(cudaGetLastError());
>     }
>   }
>   template <class T>
>   std::vector<T> copy(const T* at, std::size_t n) {
>     std::vector<T> out(n);
>     if (n != 0 && ok()) {
>       check(cudaMemcpy(out.data(), at, n * sizeof(T), cudaMemcpyDeviceToHost));
>     }
>     return out;
>   }
>   template <class T>
>   T read(const T* at) {
>     return copy(at, 1)[0];
>   }
>   template <class T>
>   const T* put(Array<T>& to, const std::vector<T>& from) {
>     T* at = to.resize(std::max<std::size_t>(1, from.size()));
>     if (!from.empty() && ok()) {
>       check(cudaMemcpy(at, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice));
>     }
>     return at;
>   }
>
>   bool ok() const { return why_.empty(); }
>   const std::string& why() const { return why_; }
>   void fail(const std::string& why) {
>     if (ok()) {
>       why_ = why;
>     }
>   }
>   void check(cudaError_t e) {
>     if (e != cudaSuccess) {
>       fail(cudaGetErrorString(e));
>     }
>   }
>
>   // Taking memory from the card is slow, so small pieces are kept for the next one who asks.
>   // `bytes`: what is wanted, and then what was given. `least`: what will do.
>   void* take(std::size_t& bytes, std::size_t least) {
>     if (!ok()) {
>       return nullptr;
>     }
>     bytes = rounded(bytes);
>     const auto kept = kept_.find(bytes);
>     if (kept != kept_.end()) {
>       void* p = kept->second;
>       kept_.erase(kept);
>       return p;
>     }
>     void* p = nullptr;
>     if (cudaMalloc(&p, bytes) == cudaSuccess) {
>       return p;
>     }
>     empty();
>     bytes = rounded(least);
>     check(cudaMalloc(&p, bytes));
>     return ok() ? p : nullptr;
>   }
>   void give_back(void* p, std::size_t bytes) {
>     if (p == nullptr) {
>       return;
>     }
>     if (rounded(bytes) <= kKept) {
>       kept_.emplace(rounded(bytes), p);
>     } else {
>       cudaFree(p);
>     }
>   }
>   void empty() {
>     for (const auto& [bytes, p] : kept_) {
>       cudaFree(p);
>     }
>     kept_.clear();
>   }
>
>  private:
>   static constexpr std::size_t kKept = std::size_t{1} << 28;
>   static std::size_t rounded(std::size_t bytes) {
>     if (bytes > kKept) {
>       return (bytes + 65535) / 65536 * 65536;
>     }
>     std::size_t n = 4096;
>     while (n < bytes) {
>       n *= 2;
>     }
>     return n;
>   }
>   std::multimap<std::size_t, void*> kept_;
>   std::string why_;
> };
>
> __global__ void ask(View view, const double* points, Answer* out, unsigned count) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < count) {
>     out[i] = brep::brick::lookup(view, points[3 * i], points[3 * i + 1], points[3 * i + 2]);
>   }
> }
>
> class Engine final : public BrickEngine {
>  public:
>   Engine() : tree_(run_), points_(run_), answers_(run_) {}
>
>   bool load(const brep::Bricks& b) {
>     view_ = b.view();
>     view_.grid = run_.put(tree_.grid, b.grid);
>     view_.nodes = run_.put(tree_.nodes, b.nodes);
>     view_.cells = run_.put(tree_.cells, b.cells);
>     view_.words = run_.put(tree_.words, b.words);
>     tree_.blocks = static_cast<unsigned>(b.nodes.size() / 8);
>     tree_.cell_count = static_cast<unsigned>(b.cells.size());
>     tree_.word_count = static_cast<unsigned>(b.words.size());
>     return ready();
>   }
>   bool make(const brep::brick::Tables& tables, double& seconds) {
>     run_.check(cudaDeviceSynchronize());
>     const Clock::time_point start = Clock::now();
>     build_all(run_, tables, tree_, view_);
>     run_.check(cudaDeviceSynchronize());
>     seconds = since(start);
>     run_.empty();
>     return ready();
>   }
>
>   std::string device() const override { return name_; }
>   const std::string& why() const { return run_.why(); }
>
>   bool copy(brep::Bricks& out, std::string& why) override {
>     out.shape = view_;
>     out.slack = view_.slack;
>     out.grid = run_.copy(tree_.grid.data(), std::size_t{1} << (3 * view_.grid_level));
>     out.nodes = run_.copy(tree_.nodes.data(), std::size_t{8} * tree_.blocks);
>     out.cells = run_.copy(tree_.cells.data(), tree_.cell_count);
>     out.words = run_.copy(tree_.words.data(), tree_.word_count);
>     why = run_.why();
>     return run_.ok();
>   }
>
>   bool evaluate(std::span<const Vec3> points, std::span<Answer> out, BrickTimes& times,
>                 std::string& why) override {
>     const Clock::time_point start = Clock::now();
>     times = {};
>     const std::size_t n = std::min(points.size(), out.size());
>     for (std::size_t at = 0; at < n && run_.ok(); at += kBatch) {
>       const std::size_t count = std::min(kBatch, n - at);
>       run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
>                             cudaMemcpyHostToDevice));
>       run_.check(cudaDeviceSynchronize());
>       const Clock::time_point kernel = Clock::now();
>       ask<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
>           view_, reinterpret_cast<const double*>(points_.data()), answers_.data(),
>           static_cast<unsigned>(count));
>       run_.check(cudaGetLastError());
>       run_.check(cudaDeviceSynchronize());
>       times.kernel += since(kernel);
>       run_.check(cudaMemcpy(out.data() + at, answers_.data(), count * sizeof(Answer),
>                             cudaMemcpyDeviceToHost));
>     }
>     times.total = since(start);
>     why = run_.why();
>     return run_.ok();
>   }
>
>  private:
>   static constexpr std::size_t kBatch = std::size_t{1} << 22;
>
>   bool ready() {
>     cudaDeviceProp device{};
>     run_.check(cudaGetDeviceProperties(&device, 0));
>     name_ = device.name;
>     points_.resize(kBatch);
>     answers_.resize(kBatch);
>     return run_.ok();
>   }
>
>   std::string name_;
>   View view_{};
>   OnCard run_;
>   brep::brick::Tree<OnCard> tree_;
>   OnCard::Array<Vec3> points_;
>   OnCard::Array<Answer> answers_;
> };
>
> static bool card_there(std::string& why) {
>   int devices = 0;
>   if (cudaGetDeviceCount(&devices) != cudaSuccess || devices == 0) {
>     why = "no graphics card that runs CUDA was found";
>     return false;
>   }
>   return true;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why) {
>   if (!card_there(why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>();
>   const bool good = engine->load(bricks);
>   why = engine->why();
>   return good ? std::move(engine) : nullptr;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables& tables, double& seconds,
>                                                 std::string& why) {
>   if (!card_there(why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>();
>   const bool good = engine->make(tables, seconds);
>   why = engine->why();
>   return good ? std::move(engine) : nullptr;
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
- [[BrickEnginebuild()_1]] - `contains` [EXTRACTED]
- [[BrickEnginecreate()]] - `contains` [EXTRACTED]
- [[Clock_1]] - `contains` [EXTRACTED]
- [[Engine]] - `contains` [EXTRACTED]
- [[OnCard]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[ask()]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[card_there()]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cuda_runtime]] - `imports` [EXTRACTED]
- [[map_5]] - `imports` [EXTRACTED]
- [[pinned()]] - `contains` [EXTRACTED]
- [[since()_1]] - `contains` [EXTRACTED]
- [[step()]] - `contains` [EXTRACTED]
- [[string_74]] - `imports` [EXTRACTED]
- [[unpin()]] - `contains` [EXTRACTED]
- [[vector_79]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190