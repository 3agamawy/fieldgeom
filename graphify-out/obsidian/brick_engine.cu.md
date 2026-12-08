---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# brick_engine.cu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/gpu/brick_engine.cu](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu) · 766 lines

Recent commits:

- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `793ac57d4` · Toolpaths can stay on the GPU, and a test of the GPU alone
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```text
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks on the graphics card: building them and asking them. Everything that decides an
// answer is in brick_kernel.h, brick_parts.h and brick_tree.h.
```

> [!abstract]- Full source (766 lines)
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
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::gpu {
>
> using brep::brick::Answer;
> using brep::brick::Ball;
> using brep::brick::Cell;
> using brep::brick::Open;
> using brep::brick::Placed;
> using brep::brick::Pose;
> using brep::brick::Poses;
> using brep::brick::Score;
> using brep::brick::View;
> using Formula = prim::formula::View;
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
> // The solids of a kernel, and the designs or null. One that is where it was read comes with the call, which is quicker
> // than reading it from a list, and all the code for places falls away.
> struct Solids {
>   View alone;
>   const Placed* list;
>   unsigned count;
>   const Formula* designs;
> };
> __device__ inline Placed only(const Solids& solids) {
>   Placed one{};
>   one.view = solids.alone;
>   one.still = 1;
>   return one;
> }
>
> // What the first run could not answer, for a second one with brick_fine.h.
> struct Again {
>   unsigned* list;
>   unsigned* count;
>
>   __device__ void add(unsigned i) const { list[atomicAdd(count, 1U)] = i; }
> };
>
> // The first run, kAgain false, takes `count` points. The second takes those on the list, from
> // `from` on.
> template <bool kAlone, bool kAgain>
> __global__ void ask(Solids solids, const double* points, Answer* out, Again again, unsigned from,
>                     unsigned count) {
>   const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
>   if (k >= count) {
>     return;
>   }
>   const unsigned i = kAgain ? again.list[from + k] : k;
>   const double* p = points + 3 * i;
>   Answer a;
>   if constexpr (kAlone) {
>     const Placed one = only(solids);
>     a = brep::brick::lookup<kAgain>(&one, 1, p[0], p[1], p[2]);
>   } else {
>     a = brep::brick::lookup<kAgain>(solids.list, solids.count, p[0], p[1], p[2]);
>   }
>   out[i] = a;
>   if (!kAgain && (kAlone ? may_look_again(solids.alone, a) : a.state == brep::brick::kAskReference)) {
>     again.add(i);
>   }
> }
>
> __global__ void ask_design(const Formula* designs, unsigned design, const double* points,
>                            prim::formula::Answer* out, unsigned count) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < count) {
>     const Formula view = designs[design];
>     const double* p = points + 3 * i;
>     out[i] = evaluate(view, prim::formula::point(view, p[0], p[1], p[2]));
>   }
> }
>
> // The scores of all runs while they are being worked out.
> struct Board {
>   unsigned long long* best;  // key() of the nearest pose of each run
>   unsigned* low;             // Score::at_least, as ordered()
>   unsigned* gouging;
>   unsigned* unsure;
>   Score* nearest;  // what the nearest pose says
>   Open* open;
>   unsigned* open_count;
>   unsigned open_room;
> };
>
> // Numbers in the order of the floats.
> __host__ __device__ inline unsigned ordered(float x) {
>   const unsigned u = brep::brick::word(&x);
>   return (u >> 31) != 0U ? ~u : u | 0x80000000U;
> }
> __host__ __device__ inline float unordered(unsigned u) {
>   u = (u >> 31) != 0U ? u & 0x7FFFFFFFU : ~u;
>   float x;
>   std::memcpy(&x, &u, 4);
>   return x;
> }
> __device__ inline unsigned long long key(const Score& s) {
>   return (static_cast<unsigned long long>(ordered(s.clearance)) << 32) | s.pose;
> }
>
> // kDesigns: there are designs. Without them all their code falls away.
> template <bool kAlone, bool kAgain, bool kDesigns>
> __global__ void score_poses(Solids solids, const Ball* body, unsigned balls, float reach,
>                             Poses poses, unsigned base, Again again, unsigned from,
>                             unsigned n, unsigned first, float tolerance, Board board, Score* said) {
>   const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
>   if (k >= n) {
>     return;
>   }
>   const unsigned i = kAgain ? again.list[from + k] : k;
>   const Pose pose = poses[base + i];
>   const unsigned run = pose.run;
>   brep::brick::PoseScore o;
>   if constexpr (kAlone) {
>     const Placed one = only(solids);
>     o = brep::brick::score_pose<kAgain>(&one, 1, nullptr, body, balls, reach, pose);
>   } else {
>     o = brep::brick::score_pose<kAgain>(solids.list, solids.count,
>                                         kDesigns ? solids.designs : nullptr, body, balls, reach,
>                                         pose);
>   }
>   if (!kAgain && is_open(o)) {
>     again.add(i);
>     return;
>   }
>   unsigned slot = board.open_room;
>   if (is_open(o)) {
>     slot = atomicAdd(board.open_count, 1U);
>   }
>   const bool listed = slot < board.open_room;
>   const Score s = add_pose(o, first + i, tolerance, listed);
>   if (listed) {
>     board.open[slot] = {first + i, o.open, s.gouging, s.unsure};
>   }
>   said[i] = s;
>   if (s.pose != brep::brick::kNoPose) {
>     atomicMin(board.best + run, key(s));
>   }
>   atomicMin(board.low + run, ordered(s.at_least));
>   if (s.gouging != 0U) {
>     atomicAdd(board.gouging + run, 1U);
>   }
>   if (s.unsure != 0U) {
>     atomicAdd(board.unsure + run, 1U);
>   }
> }
>
> // Keeps what the nearest pose of each run says, if it is one of these.
> __global__ void keep_nearest(Poses poses, unsigned base, unsigned n, Board board, const Score* said) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < n && said[i].pose != brep::brick::kNoPose) {
>     const unsigned run = poses[base + i].run;
>     if (board.best[run] == key(said[i])) {
>       board.nearest[run] = said[i];
>     }
>   }
> }
>
> class Engine final : public BrickEngine {
>  public:
>   explicit Engine(int device)
>       : device_(device),
>         tree_(run_),
>         faces_(run_),
>         curves_(run_),
>         uses_(run_),
>         face_at_(run_),
>         fine_(run_),
>         again_(run_),
>         again_count_(run_),
>         placed_(run_),
>         points_(run_),
>         answers_(run_),
>         body_(run_),
>         poses_(run_),
>         kept_poses_(run_),
>         said_(run_),
>         nearest_(run_),
>         best_(run_),
>         counts_(run_),
>         open_(run_),
>         steps_(run_),
>         designs_(run_),
>         said_design_(run_) {
>     use();
>   }
>   ~Engine() override { use(); }
>
>   bool load(const brep::Bricks& b) {
>     view_ = b.view();
>     view_.grid = run_.put(tree_.grid, b.grid);
>     view_.nodes = run_.put(tree_.nodes, b.nodes);
>     view_.cells = run_.put(tree_.cells, b.cells);
>     view_.words = run_.put(tree_.words, b.words);
>     view_.fine = nullptr;
>     if (b.tables != nullptr) {
>       keep(*b.tables);
>     }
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
>     keep(tables);
>     run_.empty();
>     return ready();
>   }
>
>   // The others keep the bricks. This one knows where they stand.
>   bool stand(std::vector<std::shared_ptr<BrickEngine>> solids, std::span<const Place> places) {
>     std::vector<Placed> all;
>     for (const Place& p : places) {
>       const auto* from = p.solid < solids.size() ? static_cast<Engine*>(solids[p.solid].get()) : nullptr;
>       if (from == nullptr || from->device_ != device_ || from->places_ != 1) {
>         run_.fail("a place without a solid of this card");
>         return false;
>       }
>       all.push_back(brep::brick::placed(from->view_, p.at, p.box));
>     }
>     if (all.empty()) {
>       run_.fail("there is no solid");
>       return false;
>     }
>     if (all.size() == 1 && all[0].still != 0) {
>       alone_ = true;
>       view_ = all[0].view;
>     }
>     solids_ = std::move(solids);
>     return ready(all);
>   }
>   int card() const { return device_; }
>   // For designs alone.
>   bool no_solids() { return ready(std::vector<Placed>{}); }
>
>   bool designs(std::span<const Formula> designs, std::string& why) override {
>     use();
>     std::vector<prim::formula::Step> steps;
>     std::vector<std::size_t> at;
>     for (const Formula& d : designs) {
>       at.push_back(steps.size());
>       steps.insert(steps.end(), d.steps, d.steps + d.count);
>     }
>     const prim::formula::Step* all_steps = run_.put(steps_, steps);
>     std::vector<Formula> views(designs.begin(), designs.end());
>     for (std::size_t i = 0; i < views.size(); ++i) {
>       views[i].steps = all_steps + at[i];
>     }
>     run_.put(designs_, views);
>     design_count_ = run_.ok() ? views.size() : 0;
>     most_steps_ = 0;
>     for (const Formula& v : views) {
>       most_steps_ = std::max<std::size_t>(most_steps_, v.count);
>     }
>     why = run_.why();
>     return run_.ok();
>   }
>   std::size_t designs() const override { return design_count_; }
>
>   bool evaluate(std::uint32_t design, std::span<const Vec3> points,
>                 std::span<prim::formula::Answer> out, BrickTimes& times, std::string& why) override {
>     use();
>     times = {};
>     if (design >= design_count_) {
>       why = "there is no such design";
>       return false;
>     }
>     const Clock::time_point start = Clock::now();
>     const std::size_t n = std::min(points.size(), out.size());
>     const std::size_t most = kBatch / (1 + most_steps_ / 32);
>     points_.resize(std::min(most, n));
>     said_design_.resize(std::min(most, n));
>     for (std::size_t at = 0; at < n && run_.ok(); at += most) {
>       const std::size_t count = std::min(most, n - at);
>       run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
>                             cudaMemcpyHostToDevice));
>       const Clock::time_point kernel = Clock::now();
>       if (run_.ok()) {
>         ask_design<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
>             designs_.data(), design, reinterpret_cast<const double*>(points_.data()),
>             said_design_.data(), static_cast<unsigned>(count));
>         run_.check(cudaGetLastError());
>         run_.check(cudaDeviceSynchronize());
>       }
>       times.kernel += since(kernel);
>       run_.check(cudaMemcpy(out.data() + at, said_design_.data(),
>                             count * sizeof(prim::formula::Answer), cudaMemcpyDeviceToHost));
>     }
>     times.total = since(start);
>     why = run_.why();
>     return run_.ok();
>   }
>
>   std::string device() const override { return name_; }
>   const std::string& why() const { return run_.why(); }
>
>   bool copy(brep::Bricks& out, std::string& why) override {
>     use();
>     out.shape = view_;
>     out.shape.fine = nullptr;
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
>     use();
>     const Clock::time_point start = Clock::now();
>     times = {};
>     const std::size_t n = std::min(points.size(), out.size());
>     const std::size_t most = kBatch / (1 + places_ / 4);
>     points_.resize(std::min(most, n));
>     answers_.resize(std::min(most, n));
>     for (std::size_t at = 0; at < n && run_.ok(); at += most) {
>       const std::size_t count = std::min(most, n - at);
>       run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
>                             cudaMemcpyHostToDevice));
>       run_.check(cudaDeviceSynchronize());
>       const Clock::time_point kernel = Clock::now();
>       const auto* at_points = reinterpret_cast<const double*>(points_.data());
>       const Again again = none_again(count);
>       const auto quick = alone_ ? ask<true, false> : ask<false, false>;
>       quick<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
>           solids(), at_points, answers_.data(), again, 0U, static_cast<unsigned>(count));
>       run_.check(cudaGetLastError());
>       const auto fine = alone_ ? ask<true, true> : ask<false, true>;
>       in_pieces(again, 1U << 18, [&](unsigned from, unsigned some) {
>         fine<<<(some + 255U) / 256U, 256>>>(solids(), at_points, answers_.data(), again, from, some);
>       });
>       times.kernel += since(kernel);
>       run_.check(cudaMemcpy(out.data() + at, answers_.data(), count * sizeof(Answer),
>                             cudaMemcpyDeviceToHost));
>     }
>     times.total = since(start);
>     why = run_.why();
>     return run_.ok();
>   }
>
>   bool keep(std::span<const Pose> poses, std::string& why) override {
>     use();
>     kept_ = {};
>     run_.put(kept_poses_, std::vector<Pose>(poses.begin(), poses.end()));
>     why = run_.why();
>     if (run_.ok()) {
>       kept_ = poses;
>     }
>     return run_.ok();
>   }
>
>   bool score(std::span<const Ball> body, const Poses& poses, float tolerance,
>              const TakePoses& take, std::span<Score> runs, std::vector<Open>& open,
>              std::string& why) override {
>     use();
>     const std::size_t n = runs.size();
>     const auto balls = static_cast<unsigned>(body.size());
>     // Short enough for Windows, which stops a card that is busy for two seconds.
>     const bool with = design_count_ != 0;
>     const std::size_t work = 1 + places_ / 4 + (with ? most_steps_ / 16 : 0);
>     const std::size_t most =
>         std::clamp<std::size_t>((std::size_t{1} << 23) / balls / work, 256, 1U << 18);
>     const float reach = brep::brick::reach_of(body);
>     run_.put(body_, std::vector<Ball>(body.begin(), body.end()));
>     run_.put(nearest_, std::vector<Score>(n));
>     run_.put(best_, std::vector<unsigned long long>(n, ~0ULL));
>     std::vector<unsigned> counts(3 * n + 1, 0U);
>     std::fill_n(counts.begin(), n, ordered(brep::brick::kFar));
>     run_.put(counts_, counts);
>     const bool here =
>         poses.count != 0 && kept_.data() == poses.at && kept_.size() == poses.count;
>     Poses there = poses;
>     poses_.resize(most);
>     said_.resize(most);
>     open_.resize(kOpenRoom);
>     const Board board{best_.data(),    counts_.data(), counts_.data() + n, counts_.data() + 2 * n,
>                       nearest_.data(), open_.data(),   counts_.data() + 3 * n, kOpenRoom};
>     std::size_t first = 0;
>     std::size_t count = 0;
>     while (run_.ok() && take(first, count)) {
>       for (const std::size_t end = first + count; first < end && run_.ok(); first += most) {
>         const auto some = static_cast<unsigned>(std::min(most, end - first));
>         unsigned base = static_cast<unsigned>(first);
>         there.at = kept_poses_.data();
>         if (!here) {
>           std::vector<Pose> made;
>           for (unsigned i = 0; i < some && poses.versions != 1; ++i) {
>             made.push_back(poses[first + i]);
>           }
>           run_.check(cudaMemcpy(poses_.data(), made.empty() ? poses.at + first : made.data(),
>                                 some * sizeof(Pose), cudaMemcpyHostToDevice));
>           there = Poses(std::span<const Pose>(poses_.data(), some));
>           base = 0;
>         }
>         if (!run_.ok()) {
>           break;
>         }
>         const Again again = none_again(some);
>         const auto quick = with     ? score_poses<false, false, true>
>                            : alone_ ? score_poses<true, false, false>
>                                     : score_poses<false, false, false>;
>         quick<<<(some + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base, again, 0U, some, static_cast<unsigned>(first),
>                                              tolerance, board, said_.data());
>         run_.check(cudaGetLastError());
>         const auto fine = with     ? score_poses<false, true, true>
>                           : alone_ ? score_poses<true, true, false>
>                                    : score_poses<false, true, false>;
>         in_pieces(again, 1U << 14, [&](unsigned from, unsigned n_again) {
>           fine<<<(n_again + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base, again, from, n_again,
>                                                  static_cast<unsigned>(first), tolerance, board,
>                                                  said_.data());
>         });
>         keep_nearest<<<(some + 127U) / 128U, 128>>>(there, base, some, board, said_.data());
>         run_.check(cudaGetLastError());
>         run_.check(cudaDeviceSynchronize());
>       }
>     }
>     counts = run_.copy(counts_.data(), counts.size());
>     const std::vector<Score> nearest = run_.copy(nearest_.data(), n);
>     const std::vector<Open> left =
>         run_.copy(open_.data(), std::min<std::size_t>(kOpenRoom, counts[3 * n]));
>     why = run_.why();
>     if (!run_.ok()) {
>       return false;
>     }
>     for (std::size_t i = 0; i < n; ++i) {
>       Score s = nearest[i];
>       s.at_least = unordered(counts[i]);
>       s.gouging = counts[n + i];
>       s.unsure = counts[2 * n + i];
>       merge(runs[i], s);
>     }
>     open.insert(open.end(), left.begin(), left.end());
>     return true;
>   }
>
>  private:
>   static constexpr std::size_t kBatch = std::size_t{1} << 22;
>   static constexpr unsigned kOpenRoom = 1U << 20;
>
>   // An empty list with room for `most`.
>   Again none_again(std::size_t most) {
>     again_.resize(most);
>     run_.put(again_count_, std::vector<unsigned>{0U});
>     return {again_.data(), again_count_.data()};
>   }
>   // Runs `go` over the list, in pieces that are short enough for Windows.
>   template <class Go>
>   void in_pieces(const Again& again, unsigned piece, const Go& go) {
>     const unsigned n = run_.read(again.count);
>     for (unsigned from = 0; from < n && run_.ok(); from += piece) {
>       go(from, std::min(piece, n - from));
>       run_.check(cudaGetLastError());
>       run_.check(cudaDeviceSynchronize());
>     }
>   }
>
>   // The card of this engine, for the thread that asks.
>   void use() { run_.check(cudaSetDevice(device_)); }
>
>   // The tables, for the second look.
>   void keep(const brep::brick::Tables& t) {
>     const brep::brick::PartsT<double> parts{run_.put(faces_, t.faces),
>                                             run_.put(curves_, t.curves),
>                                             run_.put(uses_, t.uses), nullptr};
>     view_.fine = run_.put(fine_, std::vector<brep::brick::Fine>{
>                                      fine_of(t, parts, run_.put(face_at_, t.face_at))});
>   }
>
>   Solids solids() const { return {view_, placed_.data(), places_, designs_.data()}; }
>
>   bool ready() {
>     alone_ = true;
>     return ready({brep::brick::placed(view_)});
>   }
>   bool ready(const std::vector<Placed>& all) {
>     run_.put(placed_, all);
>     places_ = static_cast<unsigned>(all.size());
>     cudaDeviceProp device{};
>     run_.check(cudaGetDeviceProperties(&device, device_));
>     name_ = device.name;
>     return run_.ok();
>   }
>
>   int device_;
>   std::string name_;
>   View view_{};
>   OnCard run_;
>   brep::brick::Tree<OnCard> tree_;
>   OnCard::Array<brep::brick::FaceT<double>> faces_;
>   OnCard::Array<brep::brick::CurveT<double>> curves_;
>   OnCard::Array<brep::brick::UseT<double>> uses_;
>   OnCard::Array<unsigned> face_at_;
>   OnCard::Array<brep::brick::Fine> fine_;
>   OnCard::Array<unsigned> again_;
>   OnCard::Array<unsigned> again_count_;
>   OnCard::Array<Placed> placed_;
>   unsigned places_ = 0;
>   bool alone_ = false;  // one solid, where it was read
>   std::vector<std::shared_ptr<BrickEngine>> solids_;
>   OnCard::Array<Vec3> points_;
>   OnCard::Array<Answer> answers_;
>   OnCard::Array<Ball> body_;
>   OnCard::Array<Pose> poses_;
>   OnCard::Array<Pose> kept_poses_;
>   std::span<const Pose> kept_;  // where they came from. Never read
>   OnCard::Array<Score> said_;
>   OnCard::Array<Score> nearest_;
>   OnCard::Array<unsigned long long> best_;
>   OnCard::Array<unsigned> counts_;
>   OnCard::Array<Open> open_;
>   OnCard::Array<prim::formula::Step> steps_;
>   OnCard::Array<Formula> designs_;
>   OnCard::Array<prim::formula::Answer> said_design_;
>   std::size_t design_count_ = 0;
>   std::size_t most_steps_ = 0;  // of any design
> };
>
> int devices() {
>   int count = 0;
>   return cudaGetDeviceCount(&count) == cudaSuccess ? count : 0;
> }
>
> static bool card_there(int device, std::string& why) {
>   if (device < 0 || device >= devices()) {
>     why = devices() == 0 ? "no graphics card that runs CUDA was found"
>                          : "there is no graphics card number " + std::to_string(device);
>     return false;
>   }
>   return true;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why,
>                                                  int device) {
>   if (!card_there(device, why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>(device);
>   const bool good = engine->load(bricks);
>   why = engine->why();
>   return good ? std::move(engine) : nullptr;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables& tables, double& seconds,
>                                                 std::string& why, int device) {
>   if (!card_there(device, why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>(device);
>   const bool good = engine->make(tables, seconds);
>   why = engine->why();
>   return good ? std::move(engine) : nullptr;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::empty(std::string& why, int device) {
>   if (!card_there(device, why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>(device);
>   const bool good = engine->no_solids();
>   why = engine->why();
>   return good ? std::move(engine) : nullptr;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::join(std::vector<std::shared_ptr<BrickEngine>> solids,
>                                                std::span<const Place> places, std::string& why) {
>   if (solids.empty() || solids[0] == nullptr) {
>     why = "there is no solid";
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>(static_cast<Engine*>(solids[0].get())->card());
>   const bool good = engine->stand(std::move(solids), places);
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
- [[Again]] - `contains` [EXTRACTED]
- [[Board]] - `contains` [EXTRACTED]
- [[BrickEnginebuild()_1]] - `contains` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `contains` [EXTRACTED]
- [[BrickEngineempty()_1]] - `contains` [EXTRACTED]
- [[BrickEnginejoin()_1]] - `contains` [EXTRACTED]
- [[Clock]] - `contains` [EXTRACTED]
- [[Engine]] - `contains` [EXTRACTED]
- [[Formula_2]] - `contains` [EXTRACTED]
- [[OnCard]] - `contains` [EXTRACTED]
- [[Solids]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[ask()_1]] - `contains` [EXTRACTED]
- [[ask_design()]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[card_there()]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cuda_runtime]] - `imports` [EXTRACTED]
- [[devices()]] - `contains` [EXTRACTED]
- [[keep_nearest()]] - `contains` [EXTRACTED]
- [[key()]] - `contains` [EXTRACTED]
- [[map_7]] - `imports` [EXTRACTED]
- [[only()]] - `contains` [EXTRACTED]
- [[ordered()]] - `contains` [EXTRACTED]
- [[pinned()]] - `contains` [EXTRACTED]
- [[score_poses()]] - `contains` [EXTRACTED]
- [[since()]] - `contains` [EXTRACTED]
- [[step()]] - `contains` [EXTRACTED]
- [[string_101]] - `imports` [EXTRACTED]
- [[unordered()]] - `contains` [EXTRACTED]
- [[unpin()]] - `contains` [EXTRACTED]
- [[vector_103]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132