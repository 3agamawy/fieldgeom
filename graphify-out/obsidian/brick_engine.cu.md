---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# brick_engine.cu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/gpu/brick_engine.cu](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu) · 1,259 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `bf23d964c` · GPU: building the bricks takes half the memory it took
- 2026-12-10 · `83dcecce9` · bricks: solids without freeform faces do not pay for them on the GPU
- 2026-12-09 · `03d2f4833` · bricks: buffers grow by an eighth more than they need, and the bits of the test parts are kept
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `793ac57d4` · Toolpaths can stay on the GPU, and a test of the GPU alone
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- and 4 earlier

Opening comment:

```text
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks on the graphics card: building them and asking them. Everything that decides an
// answer is in brick_kernel.h, brick_parts.h and brick_tree.h.
```

> [!abstract]- Full source (1,259 lines)
> ```text
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The bricks on the graphics card: building them and asking them. Everything that decides an
> // answer is in brick_kernel.h, brick_parts.h and brick_tree.h.
> #include <cuda.h>
> #include <cuda_runtime.h>
>
> #include <algorithm>
> #include <chrono>
> #include <map>
> #include <string>
> #include <type_traits>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/gpu/brick_engine.h"
> #include "fieldgeom/gpu/interval_probe.h"
>
> namespace fg::gpu {
>
> using brep::brick::Answer;
> using brep::brick::Ball;
> using brep::brick::Cell;
> using brep::brick::Later;
> using brep::brick::Open;
> using brep::brick::Placed;
> using brep::brick::Pose;
> using brep::brick::Poses;
> using brep::brick::PoseScore;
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
> __global__ void step(F f, unsigned from, unsigned n) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < n) {
>     f(from + i);
>   }
> }
>
> // Windows stops a card that is busy for two seconds. How long a freeform face takes cannot be told
> // beforehand, so the portions follow what the last one took.
> void follow(std::size_t& portion, double seconds) {
>   if (seconds < 0.05) {
>     portion *= 2;
>   } else if (seconds > 0.3) {
>     portion = std::max<std::size_t>(portion / 4, 256);
>   }
> }
>
> // The driver's calls that put memory behind addresses set aside beforehand, so that a piece of
> // memory can grow where it is. They are looked up, not linked: the program must also start where
> // there is no driver. `step`: pieces are multiples of it. 0: this GPU cannot do it.
> struct Driver {
>   decltype(&cuMemAddressReserve) reserve = nullptr;
>   decltype(&cuMemAddressFree) unreserve = nullptr;
>   decltype(&cuMemCreate) create = nullptr;
>   decltype(&cuMemRelease) release = nullptr;
>   decltype(&cuMemMap) map = nullptr;
>   decltype(&cuMemUnmap) unmap = nullptr;
>   decltype(&cuMemSetAccess) access = nullptr;
>   CUmemAllocationProp kind{};
>   std::size_t step = 0;
>   std::size_t total = 0;  // the GPU's memory
>
>   static Driver of_this_gpu() {
>     Driver d;
>     decltype(&cuDeviceGet) get_device = nullptr;
>     decltype(&cuDeviceGetAttribute) attribute = nullptr;
>     decltype(&cuMemGetAllocationGranularity) granularity = nullptr;
>     const auto find = [](const char* name, auto& call) {
>       void* p = nullptr;
>       if (cudaGetDriverEntryPoint(name, &p, cudaEnableDefault) != cudaSuccess || p == nullptr) {
>         return false;
>       }
>       call = reinterpret_cast<std::remove_reference_t<decltype(call)>>(p);
>       return true;
>     };
>     int number = 0;
>     CUdevice device = 0;
>     int can = 0;
>     std::size_t step = 0;
>     std::size_t free = 0;
>     d.kind.type = CU_MEM_ALLOCATION_TYPE_PINNED;
>     d.kind.location.type = CU_MEM_LOCATION_TYPE_DEVICE;
>     if (find("cuDeviceGet", get_device) && find("cuDeviceGetAttribute", attribute) &&
>         find("cuMemGetAllocationGranularity", granularity) &&
>         find("cuMemAddressReserve", d.reserve) && find("cuMemAddressFree", d.unreserve) &&
>         find("cuMemCreate", d.create) && find("cuMemRelease", d.release) &&
>         find("cuMemMap", d.map) && find("cuMemUnmap", d.unmap) &&
>         find("cuMemSetAccess", d.access) && cudaGetDevice(&number) == cudaSuccess &&
>         get_device(&device, number) == CUDA_SUCCESS &&
>         attribute(&can, CU_DEVICE_ATTRIBUTE_VIRTUAL_MEMORY_MANAGEMENT_SUPPORTED, device) ==
>             CUDA_SUCCESS &&
>         can != 0 && cudaMemGetInfo(&free, &d.total) == cudaSuccess) {
>       d.kind.location.id = number;
>       if (granularity(&step, &d.kind, CU_MEM_ALLOC_GRANULARITY_MINIMUM) == CUDA_SUCCESS) {
>         d.step = step;
>       }
>     }
>     return d;
>   }
> };
>
> // Runs the steps of brick_tree.h on the graphics card. Remembers the first thing that failed, and
> // does nothing after it.
> class OnCard {
>   // Memory that grows where it is: addresses for all the GPU has, with memory behind the first
>   // `bytes` of them.
>   struct Range {
>     CUdeviceptr at = 0;  // 0: none
>     std::size_t bytes = 0;
>     std::size_t addresses = 0;
>     std::vector<std::pair<CUmemGenericAllocationHandle, std::size_t>> pieces;
>   };
>
>  public:
>   // At once (brick_tree.h): a quarter of what the processor takes. The lists in hand were most of
>   // the memory that building took, and fewer of them cost it little time.
>   static constexpr std::uint64_t kFaces = 1U << 18;
>   template <class T>
>   class Array {
>    public:
>     explicit Array(OnCard& run) : run_(&run) {}
>     Array(const Array&) = delete;
>     Array& operator=(const Array&) = delete;
>     ~Array() { drop(); }
>     T* data() { return data_; }
>     const T* data() const { return data_; }
>     std::size_t room() const { return room_; }
>     T* resize(std::size_t n) {
>       if (n > room_) {
>         drop();
>         take(n, n);
>       }
>       return data_;
>     }
>     // Keeps what is there. A large one grows where it is: to copy it would hold the old and the
>     // new at once, and that was most of what building a large part took (plans/P6.md, item 3).
>     T* grow(std::size_t n) {
>       if (n <= room_ || !run_->ok()) {
>         return data_;
>       }
>       if (range_.at != 0) {
>         stretch(n);
>         return data_;
>       }
>       T* old = data_;
>       const std::size_t had = room_;
>       if (n * sizeof(T) >= kLarge && run_->open(range_)) {
>         data_ = reinterpret_cast<T*>(range_.at);
>         stretch(n);
>       } else {
>         take(had == 0 ? n : std::max(n, had + had / 2), n);
>       }
>       if (old != nullptr && run_->ok()) {
>         run_->check(cudaMemcpy(data_, old, had * sizeof(T), cudaMemcpyDeviceToDevice));
>       }
>       run_->give_back(old, had * sizeof(T));
>       return data_;
>     }
>
>    private:
>     static constexpr std::size_t kLarge = std::size_t{16} << 20;
>     void drop() {
>       if (range_.at != 0) {
>         run_->close(range_);
>       } else {
>         run_->give_back(data_, room_ * sizeof(T));
>       }
>       data_ = nullptr;
>       room_ = 0;
>     }
>     void stretch(std::size_t n) {
>       run_->stretch(range_, n * sizeof(T));
>       room_ = range_.bytes / sizeof(T);
>     }
>     void take(std::size_t want, std::size_t need) {
>       std::size_t bytes = want * sizeof(T);
>       data_ = static_cast<T*>(run_->take(bytes, need * sizeof(T)));
>       room_ = data_ == nullptr ? 0 : bytes / sizeof(T);
>     }
>     OnCard* run_;
>     T* data_ = nullptr;
>     std::size_t room_ = 0;
>     Range range_;
>   };
>
>   OnCard() = default;
>   OnCard(const OnCard&) = delete;
>   OnCard& operator=(const OnCard&) = delete;
>   ~OnCard() { empty(); }
>
>   template <class F>
>   void operator()(unsigned n, const F& f) {
>     std::size_t portion = in_portions ? std::size_t{1} << 14 : n;
>     for (unsigned from = 0; from < n && ok();) {
>       const unsigned some = static_cast<unsigned>(std::min<std::size_t>(portion, n - from));
>       const Clock::time_point start = Clock::now();
>       step<<<(some + 255U) / 256U, 256>>>(f, from, some);
>       check(cudaGetLastError());
>       if (in_portions) {
>         check(cudaDeviceSynchronize());
>         follow(portion, since(start));
>       }
>       from += some;
>     }
>   }
>   bool in_portions = false;  // for solids with freeform faces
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
>   // `bytes`: what is wanted, and then what was given. `least`: what will do. Never more in all than
>   // the limit: the pieces that are kept count too.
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
>     if (bytes <= room() && cudaMalloc(&p, bytes) == cudaSuccess) {
>       live_ += bytes;
>       return p;
>     }
>     empty();
>     bytes = rounded(least);
>     if (bytes > room()) {
>       fail(kUsedUp);
>       return nullptr;
>     }
>     check(cudaMalloc(&p, bytes));
>     if (!ok()) {
>       return nullptr;
>     }
>     live_ += bytes;
>     return p;
>   }
>   void give_back(void* p, std::size_t bytes) {
>     if (p == nullptr) {
>       return;
>     }
>     if (rounded(bytes) <= kKept) {
>       kept_.emplace(rounded(bytes), p);
>     } else {
>       cudaFree(p);
>       live_ -= rounded(bytes);
>     }
>   }
>   void empty() {
>     for (const auto& [bytes, p] : kept_) {
>       cudaFree(p);
>       live_ -= bytes;
>     }
>     kept_.clear();
>   }
>
>   // Sets addresses aside. False: this GPU cannot do it.
>   bool open(Range& r) {
>     if (!asked_) {
>       driver_ = Driver::of_this_gpu();
>       asked_ = true;
>     }
>     if (driver_.step == 0) {
>       return false;
>     }
>     r.addresses = driver_.total / driver_.step * driver_.step;
>     if (driver_.reserve(&r.at, r.addresses, 0, 0, 0) != CUDA_SUCCESS) {
>       r.at = 0;
>       return false;
>     }
>     return true;
>   }
>   // Puts memory behind them, for `need` bytes: an eighth more than there was when there is room
>   // for it, else just enough.
>   void stretch(Range& r, std::size_t need) {
>     if (!ok()) {
>       return;
>     }
>     const auto more = [&](std::size_t bytes) {
>       return (bytes - r.bytes + driver_.step - 1) / driver_.step * driver_.step;
>     };
>     const std::size_t least = more(need);
>     if (add(r, std::max(least, more(r.bytes + r.bytes / 8)))) {
>       return;
>     }
>     empty();
>     if (least > room()) {
>       fail(kUsedUp);
>     } else if (!add(r, least)) {
>       check(cudaErrorMemoryAllocation);
>     }
>   }
>   void close(Range& r) {
>     cudaDeviceSynchronize();  // nothing may still be reading it
>     CUdeviceptr at = r.at;
>     for (const auto& [handle, bytes] : r.pieces) {
>       driver_.unmap(at, bytes);
>       driver_.release(handle);
>       at += bytes;
>     }
>     driver_.unreserve(r.at, r.addresses);
>     live_ -= r.bytes;
>     r = {};
>   }
>
>   // What may be taken in all, what is taken now, and what is left of the limit.
>   void limit(std::size_t bytes) { limit_ = bytes; }
>   std::size_t limit() const { return limit_; }
>   std::size_t live() const { return live_; }
>   std::size_t room() const { return live_ < limit_ ? limit_ - live_ : 0; }
>
>   static constexpr const char* kUsedUp = "the bytes allowed on the graphics card are used up";
>
>  private:
>   // One more piece of memory behind the addresses. False: there is no room for it.
>   bool add(Range& r, std::size_t bytes) {
>     if (bytes > room() || bytes > r.addresses - r.bytes) {
>       return false;
>     }
>     CUmemGenericAllocationHandle handle = 0;
>     if (driver_.create(&handle, bytes, &driver_.kind, 0) != CUDA_SUCCESS) {
>       return false;
>     }
>     const CUdeviceptr at = r.at + r.bytes;
>     if (driver_.map(at, bytes, 0, handle, 0) != CUDA_SUCCESS) {
>       driver_.release(handle);
>       return false;
>     }
>     CUmemAccessDesc access{};
>     access.location = driver_.kind.location;
>     access.flags = CU_MEM_ACCESS_FLAGS_PROT_READWRITE;
>     if (driver_.access(at, bytes, &access, 1) != CUDA_SUCCESS) {
>       driver_.unmap(at, bytes);
>       driver_.release(handle);
>       return false;
>     }
>     r.pieces.emplace_back(handle, bytes);
>     r.bytes += bytes;
>     live_ += bytes;
>     return true;
>   }
>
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
>   Driver driver_;
>   bool asked_ = false;  // what the driver can do
>   std::string why_;
>   std::size_t limit_ = kNoLimit;
>   std::size_t live_ = 0;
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
> // kPatches: with the code for freeform faces. Solids without any go a good deal faster without it.
> template <bool kAlone, bool kAgain, bool kPatches>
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
>     a = brep::brick::lookup<kAgain, kPatches>(&one, 1, p[0], p[1], p[2]);
>   } else {
>     a = brep::brick::lookup<kAgain, kPatches>(solids.list, solids.count, p[0], p[1], p[2]);
>   }
>   out[i] = a;
>   if (!kAgain && (kAlone ? may_look_again(solids.alone, a) : a.state == brep::brick::kAskReference)) {
>     again.add(i);
>   }
> }
>
> template <prim::formula::Look kLook>
> __global__ __launch_bounds__(256, 2) void ask_design(const Formula* designs, unsigned design, const double* points,
>                            prim::formula::Answer* out, unsigned count) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < count) {
>     const Formula view = designs[design];
>     const double* p = points + 3 * i;
>     out[i] = prim::formula::evaluate<kLook>(view, prim::formula::point(view, p[0], p[1], p[2]));
>   }
> }
>
> __global__ void map_designs(const Formula* designs, prim::formula::Active* out, unsigned from,
>                             unsigned count) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i < count) {
>     const unsigned at = from + i;
>     const Formula view = designs[at / prim::formula::kMapCells];
>     if (view.map != nullptr) {
>       out[at] = map_cell(view, at % prim::formula::kMapCells);
>     }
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
> // What the tool is tried in. The code for everything else falls away: what a lane could need takes
> // room from the lanes next to it.
> enum Field { kAloneSolid, kSolids, kDesigns, kSolidsAndDesigns };
> // A pose that needs closer looks at its design.
> struct Saved {
>   PoseScore o;
>   Later later;
>   unsigned pose;
> };
> struct Looks {
>   Saved* list;
>   unsigned* count;
> };
>
> __device__ inline void post(const PoseScore& o, unsigned i, unsigned pose, unsigned run,
>                             float tolerance, const Board& board, Score* said) {
>   unsigned slot = board.open_room;
>   if (is_open(o)) {
>     slot = atomicAdd(board.open_count, 1U);
>   }
>   const bool listed = slot < board.open_room;
>   const Score s = add_pose(o, pose, tolerance, listed);
>   if (listed) {
>     board.open[slot] = {pose, o.open, s.gouging, s.unsure};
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
> template <Field kField, bool kAgain, bool kPatches>
> __global__ __launch_bounds__(128, !kAgain && kField >= kDesigns ? 3 : 1) void score_poses(Solids solids, const Ball* body, unsigned balls, float reach,
>                             Poses poses, unsigned base, Again again, Looks looks, unsigned from,
>                             unsigned n, unsigned first, float tolerance, Board board, Score* said) {
>   const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
>   if (k >= n) {
>     return;
>   }
>   const unsigned i = kAgain ? again.list[from + k] : k;
>   const Pose pose = poses[base + i];
>   const unsigned run = pose.run;
>   PoseScore o;
>   Later later;
>   if constexpr (kField == kAloneSolid) {
>     const Placed one = only(solids);
>     o = brep::brick::score_pose<kAgain, kPatches>(&one, 1, nullptr, body, balls, reach, pose, later);
>   } else {
>     o = brep::brick::score_pose<kAgain, kPatches>(
>         kField == kDesigns ? nullptr : solids.list, kField == kDesigns ? 0U : solids.count,
>         kField == kSolids ? nullptr : solids.designs, body, balls, reach, pose, later);
>   }
>   if (!kAgain && (is_open(o) || later.count > Later::kMost)) {
>     again.add(i);
>   } else if (!kAgain && needs_look(o, later)) {
>     looks.list[atomicAdd(looks.count, 1U)] = {o, later, i};
>   } else {
>     post(o, i, first + i, pose.run, tolerance, board, said);
>   }
> }
>
> template <prim::formula::Look kLook>
> __global__ __launch_bounds__(128, 4) void look_at_designs(Solids solids, const Ball* body, Poses poses, unsigned base,
>                                 Again again, Looks looks, unsigned from, unsigned n, unsigned first,
>                                 float tolerance, Board board, Score* said) {
>   const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
>   if (k >= n) {
>     return;
>   }
>   const Saved saved = looks.list[from + k];
>   PoseScore o = saved.o;
>   const Pose pose = poses[base + saved.pose];
>   const Formula design = solids.designs[pose.design];
>   if (brep::brick::look_closer<kLook>(design, body, pose, saved.later, solids.count, o)) {
>     post(o, saved.pose, first + saved.pose, pose.run, tolerance, board, said);
>   } else {
>     again.add(saved.pose);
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
>   explicit Engine(int device, std::size_t limit = kNoLimit)
>       : device_(device),
>         tree_(run_),
>         faces_(run_),
>         curves_(run_),
>         uses_(run_),
>         face_at_(run_),
>         fine_(run_),
>         pieces_(run_),
>         piece_tree_(run_),
>         trim_sides_(run_),
>         trim_nodes_(run_),
>         again_(run_),
>         again_count_(run_),
>         saved_(run_),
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
>         edges_(run_),
>         map_(run_),
>         designs_(run_),
>         said_design_(run_) {
>     run_.limit(limit);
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
>     view_.patches = {};
>     if (b.tables != nullptr) {
>       view_.patches = patches(*b.tables);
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
>     run_.in_portions = !tables.pieces.empty();
>     build_all(run_, tables, patches(tables), tree_, view_);
>     run_.in_portions = false;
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
>       freeform_ = freeform_ || from->freeform_;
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
>     std::vector<prim::formula::Edge> edges(1);  // never empty: without any the pointer is still one
>     std::vector<std::size_t> at;
>     std::vector<std::size_t> edges_at;
>     for (const Formula& d : designs) {
>       at.push_back(steps.size());
>       steps.insert(steps.end(), d.steps, d.steps + d.count);
>       edges_at.push_back(edges.size());
>       edges.insert(edges.end(), d.edges, d.edges + d.edge_count);
>     }
>     edges.emplace_back();
>     const prim::formula::Step* all_steps = run_.put(steps_, steps);
>     const prim::formula::Edge* all_edges = run_.put(edges_, edges);
>     const std::size_t cells = designs.size() * prim::formula::kMapCells;
>     map_.resize(cells);
>     std::vector<Formula> views(designs.begin(), designs.end());
>     for (std::size_t i = 0; i < views.size(); ++i) {
>       views[i].steps = all_steps + at[i];
>       views[i].edges = views[i].edges != nullptr ? all_edges + edges_at[i] : nullptr;
>       views[i].map =
>           views[i].cell[0] > 0.0F ? map_.data() + i * prim::formula::kMapCells : nullptr;
>     }
>     run_.put(designs_, views);
>     for (std::size_t from = 0; from < cells && run_.ok(); from += kBatch) {
>       const auto count = static_cast<unsigned>(std::min(kBatch, cells - from));
>       map_designs<<<(count + 255U) / 256U, 256>>>(designs_.data(), map_.data(),
>                                                   static_cast<unsigned>(from), count);
>       run_.check(cudaGetLastError());
>       run_.check(cudaDeviceSynchronize());
>     }
>     design_count_ = run_.ok() ? views.size() : 0;
>     most_steps_ = 0;
>     rims_ = false;
>     for (const Formula& v : views) {
>       rims_ = rims_ || v.edges == nullptr || v.spaces != 0U;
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
>         const auto ask = rims_ ? ask_design<prim::formula::kAll> : ask_design<prim::formula::kEdges>;
>         ask<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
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
>   std::size_t bytes() const override { return run_.live(); }
>
>   bool swap(const brep::Bricks& part, std::string& why) override {
>     use();
>     if (!alone_ || places_ != 1 || !solids_.empty()) {
>       why = "only the bricks of one solid where it was read can be swapped";
>       return false;
>     }
>     view_.grid_level = part.shape.grid_level;
>     view_.grid = run_.put(tree_.grid, part.grid);
>     view_.nodes = run_.put(tree_.nodes, part.nodes);
>     view_.cells = run_.put(tree_.cells, part.cells);
>     view_.words = run_.put(tree_.words, part.words);
>     tree_.blocks = static_cast<unsigned>(part.nodes.size() / 8);
>     tree_.cell_count = static_cast<unsigned>(part.cells.size());
>     tree_.word_count = static_cast<unsigned>(part.words.size());
>     why = run_.why();
>     return run_.ok();
>   }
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
>     std::size_t most = kBatch / (1 + places_ / 4);
>     if (run_.limit() != kNoLimit) {
>       // The points, their answers and the list of those asked again must fit in what is left,
>       // twice over for the rounding up of every piece of memory.
>       constexpr std::size_t kEach = 2 * (sizeof(Vec3) + sizeof(Answer) + sizeof(unsigned));
>       const std::size_t held = points_.room() * sizeof(Vec3) + answers_.room() * sizeof(Answer) +
>                                again_.room() * sizeof(unsigned);
>       most = std::clamp<std::size_t>((run_.room() + held) / kEach, 4096, most);
>     }
>     points_.resize(std::min(most, n));
>     answers_.resize(std::min(most, n));
>     for (std::size_t at = 0, count = 0; at < n && run_.ok(); at += count) {
>       count = std::min({most, n - at, freeform_ ? points_at_once_ : most});
>       run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
>                             cudaMemcpyHostToDevice));
>       run_.check(cudaDeviceSynchronize());
>       const Clock::time_point kernel = Clock::now();
>       const auto* at_points = reinterpret_cast<const double*>(points_.data());
>       const Again again = none_again(count);
>       const auto quick = freeform_ ? ask_of<false, true>() : ask_of<false, false>();
>       quick<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
>           solids(), at_points, answers_.data(), again, 0U, static_cast<unsigned>(count));
>       run_.check(cudaGetLastError());
>       const auto fine = freeform_ ? ask_of<true, true>() : ask_of<true, false>();
>       in_pieces(again.count, 1U << 18, [&](unsigned from, unsigned some) {
>         fine<<<(some + 255U) / 256U, 256>>>(solids(), at_points, answers_.data(), again, from, some);
>       });
>       if (freeform_) {
>         run_.check(cudaDeviceSynchronize());
>         if (count == points_at_once_ || since(kernel) > 0.3) {
>           follow(points_at_once_, since(kernel));
>         }
>       }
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
>     // Designs alone are quick, and large portions leave fewer lanes waiting at their ends.
>     const std::size_t more = with && places_ == 0 ? 2 : 0;
>     const std::size_t most = std::clamp<std::size_t>((std::size_t{1} << (23 + more)) / balls / work,
>                                                      256, std::size_t{1} << (18 + more));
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
>     saved_.resize(with ? most : 1);
>     open_.resize(kOpenRoom);
>     const Board board{best_.data(),    counts_.data(), counts_.data() + n, counts_.data() + 2 * n,
>                       nearest_.data(), open_.data(),   counts_.data() + 3 * n, kOpenRoom};
>     std::size_t first = 0;
>     std::size_t count = 0;
>     while (run_.ok() && take(first, count)) {
>       std::size_t done = 0;
>       for (const std::size_t end = first + count; first < end && run_.ok(); first += done) {
>         done = std::min({most, end - first, freeform_ ? poses_at_once_ : most});
>         const auto some = static_cast<unsigned>(done);
>         const Clock::time_point start = Clock::now();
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
>         const Looks looks{saved_.data(), again_count_.data() + 1};
>         const auto quick =
>             freeform_ ? score_of<false, true>(with) : score_of<false, false>(with);
>         quick<<<(some + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base,
>                                              again, looks, 0U, some, static_cast<unsigned>(first),
>                                              tolerance, board, said_.data());
>         run_.check(cudaGetLastError());
>         if (with) {
>           const auto look = rims_ ? look_at_designs<prim::formula::kAll>
>                                   : look_at_designs<prim::formula::kEdges>;
>           in_pieces(looks.count, 1U << 16, [&](unsigned from, unsigned n_looks) {
>             look<<<(n_looks + 127U) / 128U, 128>>>(solids(), body_.data(), there, base, again,
>                                                    looks, from, n_looks,
>                                                    static_cast<unsigned>(first), tolerance, board,
>                                                    said_.data());
>           });
>         }
>         const auto fine = freeform_ ? score_of<true, true>(with) : score_of<true, false>(with);
>         in_pieces(again.count, 1U << 14, [&](unsigned from, unsigned n_again) {
>           fine<<<(n_again + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base,
>                                                  again, looks, from, n_again,
>                                                  static_cast<unsigned>(first), tolerance, board,
>                                                  said_.data());
>         });
>         keep_nearest<<<(some + 127U) / 128U, 128>>>(there, base, some, board, said_.data());
>         run_.check(cudaGetLastError());
>         run_.check(cudaDeviceSynchronize());
>         if (freeform_ && (done == poses_at_once_ || since(start) > 0.3)) {
>           follow(poses_at_once_, since(start));
>         }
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
>     run_.put(again_count_, std::vector<unsigned>{0U, 0U});  // and for Looks
>     return {again_.data(), again_count_.data()};
>   }
>   // Runs `go` over the list, in pieces that are short enough for Windows.
>   template <class Go>
>   void in_pieces(const unsigned* count, unsigned piece, const Go& go) {
>     const unsigned n = run_.read(count);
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
>   // The pieces of the freeform faces.
>   // The kernel for these solids. (Designs alone have no use for kPatches.)
>   template <bool kAgain, bool kPatches>
>   auto ask_of() const {
>     return alone_ ? ask<true, kAgain, kPatches> : ask<false, kAgain, kPatches>;
>   }
>   template <bool kAgain, bool kPatches>
>   auto score_of(bool with) const {
>     return with && places_ == 0 ? score_poses<kDesigns, kAgain, false>
>            : with               ? score_poses<kSolidsAndDesigns, kAgain, kPatches>
>            : alone_             ? score_poses<kAloneSolid, kAgain, kPatches>
>                                 : score_poses<kSolids, kAgain, kPatches>;
>   }
>   brep::brick::Patches patches(const brep::brick::Tables& t) {
>     brep::brick::Patches o = t.view.patches;
>     o.pieces = run_.put(pieces_, t.pieces);
>     o.tree = run_.put(piece_tree_, t.piece_tree);
>     o.sides = run_.put(trim_sides_, t.trim_sides);
>     o.nodes = run_.put(trim_nodes_, t.trim_nodes);
>     freeform_ = !t.pieces.empty();
>     return o;
>   }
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
>   OnCard::Array<brep::brick::Piece> pieces_;
>   OnCard::Array<brep::brick::PieceNode> piece_tree_;
>   OnCard::Array<brep::brick::TrimSide> trim_sides_;
>   OnCard::Array<brep::brick::TrimNode> trim_nodes_;
>   OnCard::Array<unsigned> again_;
>   OnCard::Array<unsigned> again_count_;
>   OnCard::Array<Saved> saved_;
>   OnCard::Array<Placed> placed_;
>   unsigned places_ = 0;
>   bool rims_ = false;  // there is a design whose edges are not all known
>   bool alone_ = false;  // one solid, where it was read
>   bool freeform_ = false;  // a solid with freeform faces
>   std::size_t points_at_once_ = std::size_t{1} << 16;  // if so
>   std::size_t poses_at_once_ = std::size_t{1} << 10;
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
>   OnCard::Array<prim::formula::Edge> edges_;
>   OnCard::Array<prim::formula::Active> map_;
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
> std::size_t free_memory(int device) {
>   std::size_t free = 0;
>   std::size_t total = 0;
>   if (cudaSetDevice(device) != cudaSuccess || cudaMemGetInfo(&free, &total) != cudaSuccess) {
>     return 0;
>   }
>   return free;
> }
>
> bool short_of_memory(const std::string& why) {
>   return why == OnCard::kUsedUp || why == cudaGetErrorString(cudaErrorMemoryAllocation);
> }
>
> // fieldgeom/gpu/interval_probe.h: the one place that rounds outward, run on the device.
> template <class R>
> __global__ void interval_ops(std::uint32_t op, const Bounds<R>* a, const Bounds<R>* b,
>                              Bounds<R>* out, unsigned n) {
>   const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
>   if (i >= n) {
>     return;
>   }
>   using M = IntervalMath<R>;
>   switch (op) {
>     case 0:
>       out[i] = M::add(a[i], b[i]);
>       break;
>     case 1:
>       out[i] = M::sub(a[i], b[i]);
>       break;
>     case 2:
>       out[i] = M::mul(a[i], b[i]);
>       break;
>     case 3:
>       out[i] = M::div(a[i], b[i]);
>       break;
>     default:
>       out[i] = M::sqrt(a[i]);
>       break;
>   }
> }
>
> template <class R>
> static bool probe(IntervalOp op, std::span<const Bounds<R>> a, std::span<const Bounds<R>> b,
>                   std::span<Bounds<R>> out, std::string& why, int device) {
>   if (!card_there(device, why)) {
>     return false;
>   }
>   if (a.size() != b.size() || a.size() != out.size()) {
>     why = "the three lists are not of one length";
>     return false;
>   }
>   if (a.empty()) {
>     return true;
>   }
>   const std::size_t bytes = a.size() * sizeof(Bounds<R>);
>   void* on_card[3] = {nullptr, nullptr, nullptr};
>   cudaError_t e = cudaSetDevice(device);
>   for (void*& p : on_card) {
>     if (e == cudaSuccess) {
>       e = cudaMalloc(&p, bytes);
>     }
>   }
>   if (e == cudaSuccess) {
>     e = cudaMemcpy(on_card[0], a.data(), bytes, cudaMemcpyHostToDevice);
>   }
>   if (e == cudaSuccess) {
>     e = cudaMemcpy(on_card[1], b.data(), bytes, cudaMemcpyHostToDevice);
>   }
>   if (e == cudaSuccess) {
>     const unsigned n = static_cast<unsigned>(a.size());
>     interval_ops<R><<<(n + 255U) / 256U, 256>>>(
>         static_cast<std::uint32_t>(op), static_cast<const Bounds<R>*>(on_card[0]),
>         static_cast<const Bounds<R>*>(on_card[1]), static_cast<Bounds<R>*>(on_card[2]), n);
>     e = cudaGetLastError();
>   }
>   if (e == cudaSuccess) {
>     e = cudaDeviceSynchronize();
>   }
>   if (e == cudaSuccess) {
>     e = cudaMemcpy(out.data(), on_card[2], bytes, cudaMemcpyDeviceToHost);
>   }
>   for (void* p : on_card) {
>     if (p != nullptr) {
>       cudaFree(p);
>     }
>   }
>   if (e != cudaSuccess) {
>     why = cudaGetErrorString(e);
>     return false;
>   }
>   return true;
> }
>
> bool interval_probe(IntervalOp op, std::span<const Bounds<float>> a,
>                     std::span<const Bounds<float>> b, std::span<Bounds<float>> out,
>                     std::string& why, int device) {
>   return probe<float>(op, a, b, out, why, device);
> }
> bool interval_probe(IntervalOp op, std::span<const Bounds<double>> a,
>                     std::span<const Bounds<double>> b, std::span<Bounds<double>> out,
>                     std::string& why, int device) {
>   return probe<double>(op, a, b, out, why, device);
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why,
>                                                  int device, std::size_t limit) {
>   if (!card_there(device, why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>(device, limit);
>   const bool good = engine->load(bricks);
>   why = engine->why();
>   return good ? std::move(engine) : nullptr;
> }
>
> std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables& tables, double& seconds,
>                                                 std::string& why, int device, std::size_t limit) {
>   if (!card_there(device, why)) {
>     return nullptr;
>   }
>   auto engine = std::make_unique<Engine>(device, limit);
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
- [[BrickEnginecreate()]] - `contains` [EXTRACTED]
- [[BrickEngineempty()]] - `contains` [EXTRACTED]
- [[BrickEnginejoin()]] - `contains` [EXTRACTED]
- [[Clock_5]] - `contains` [EXTRACTED]
- [[Driver]] - `contains` [EXTRACTED]
- [[Engine]] - `contains` [EXTRACTED]
- [[Field_1]] - `contains` [EXTRACTED]
- [[Formula_14]] - `contains` [EXTRACTED]
- [[Looks]] - `contains` [EXTRACTED]
- [[OnCard]] - `contains` [EXTRACTED]
- [[Saved]] - `contains` [EXTRACTED]
- [[Solids]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[ask()_5]] - `contains` [EXTRACTED]
- [[ask_design()]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[card_there()]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cuda]] - `imports` [EXTRACTED]
- [[cuda_runtime]] - `imports` [EXTRACTED]
- [[devices()_1]] - `contains` [EXTRACTED]
- [[follow()]] - `contains` [EXTRACTED]
- [[free_memory()_1]] - `contains` [EXTRACTED]
- [[interval_ops()]] - `contains` [EXTRACTED]
- [[interval_probe()]] - `contains` [EXTRACTED]
- [[interval_probe.h]] - `imports` [EXTRACTED]
- [[keep_nearest()]] - `contains` [EXTRACTED]
- [[key()_1]] - `contains` [EXTRACTED]
- [[look_at_designs()]] - `contains` [EXTRACTED]
- [[map_16]] - `imports` [EXTRACTED]
- [[map_designs()]] - `contains` [EXTRACTED]
- [[only()_1]] - `contains` [EXTRACTED]
- [[ordered()]] - `contains` [EXTRACTED]
- [[pinned()_1]] - `contains` [EXTRACTED]
- [[post()_2]] - `contains` [EXTRACTED]
- [[probe()_2]] - `contains` [EXTRACTED]
- [[score_poses()]] - `contains` [EXTRACTED]
- [[short_of_memory()_1]] - `contains` [EXTRACTED]
- [[since()_6]] - `contains` [EXTRACTED]
- [[step()_1]] - `contains` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[type_traits]] - `imports` [EXTRACTED]
- [[unordered()]] - `contains` [EXTRACTED]
- [[unpin()_1]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82