---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 184"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# OnCard

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:57)

```text
// Runs the steps of brick_tree.h on the graphics card. Remembers the first thing that failed, and
// does nothing after it.
class OnCard {
 public:
  template <class T>
  class Array {
   public:
    explicit Array(OnCard& run) : run_(&run) {}
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    ~Array() { run_->give_back(data_, room_ * sizeof(T)); }
    T* data() { return data_; }
    const T* data() const { return data_; }
    std::size_t room() const { return room_; }
    T* resize(std::size_t n) {
      if (n > room_) {
        run_->give_back(data_, room_ * sizeof(T));
        data_ = nullptr;
        room_ = 0;
        take(n, n);
      }
      return data_;
    }
    // Keeps what is there. The old and the new are held at once while it is copied, so it grows
    // by an eighth more than it needs, not by half again (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n > room_) {
        T* old = data_;
        const std::size_t had = room_;
        take(had == 0 ? n : std::max(n, had + had / 8), n);
        if (old != nullptr && run_->ok()) {
          run_->check(cudaMemcpy(data_, old, had * sizeof(T), cudaMemcpyDeviceToDevice));
        }
        run_->give_back(old, had * sizeof(T));
      }
      return data_;
    }

   private:
    void take(std::size_t want, std::size_t need) {
      std::size_t bytes = want * sizeof(T);
      data_ = static_cast<T*>(run_->take(bytes, need * sizeof(T)));
      room_ = data_ == nullptr ? 0 : bytes / sizeof(T);
    }
    OnCard* run_;
    T* data_ = nullptr;
    std::size_t room_ = 0;
  };

  OnCard() = default;
  OnCard(const OnCard&) = delete;
  OnCard& operator=(const OnCard&) = delete;
  ~OnCard() { empty(); }

  template <class F>
  void operator()(unsigned n, const F& f) {
    std::size_t portion = in_portions ? std::size_t{1} << 14 : n;
    for (unsigned from = 0; from < n && ok();) {
      const unsigned some = static_cast<unsigned>(std::min<std::size_t>(portion, n - from));
      const Clock::time_point start = Clock::now();
      step<<<(some + 255U) / 256U, 256>>>(f, from, some);
      check(cudaGetLastError());
      if (in_portions) {
        check(cudaDeviceSynchronize());
        follow(portion, since(start));
      }
      from += some;
    }
  }
  bool in_portions = false;  // for solids with freeform faces
  template <class T>
  std::vector<T> copy(const T* at, std::size_t n) {
    std::vector<T> out(n);
    if (n != 0 && ok()) {
      check(cudaMemcpy(out.data(), at, n * sizeof(T), cudaMemcpyDeviceToHost));
    }
    return out;
  }
  template <class T>
  T read(const T* at) {
```
*… 100 more lines: [src/gpu/brick_engine.cu:55-234](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:55)*
<!-- context:end -->

## Connections
- [[dot-Array()_3]] - `references` [EXTRACTED]
- [[dot-OnCard()]] - `method` [EXTRACTED]
- [[dot-check()]] - `method` [EXTRACTED]
- [[dot-copy()_4]] - `method` [EXTRACTED]
- [[dot-empty()_1]] - `method` [EXTRACTED]
- [[dot-fail()_6]] - `method` [EXTRACTED]
- [[dot-give_back()_1]] - `method` [EXTRACTED]
- [[dot-limit()]] - `method` [EXTRACTED]
- [[dot-live()]] - `method` [EXTRACTED]
- [[dot-ok()_1]] - `method` [EXTRACTED]
- [[dot-operator=()_5]] - `method` [EXTRACTED]
- [[dot-put()_4]] - `method` [EXTRACTED]
- [[dot-read()_4]] - `method` [EXTRACTED]
- [[dot-room()_4]] - `method` [EXTRACTED]
- [[dot-rounded()_1]] - `method` [EXTRACTED]
- [[dot-take()_5]] - `method` [EXTRACTED]
- [[dot-why()_1]] - `method` [EXTRACTED]
- [[dot-~OnCard()]] - `method` [EXTRACTED]
- [[Array]] - `contains` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[in_portions]] - `defines` [EXTRACTED]
- [[kKept]] - `defines` [EXTRACTED]
- [[kUsedUp]] - `defines` [EXTRACTED]
- [[kept__1]] - `defines` [EXTRACTED]
- [[multimap]] - `references` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184