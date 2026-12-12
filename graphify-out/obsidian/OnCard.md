---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# OnCard

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:115](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:115)

```text
// Runs the steps of brick_tree.h on the graphics card. Remembers the first thing that failed, and
// does nothing after it.
class OnCard {
  // Memory that grows where it is: addresses for all the GPU has, with memory behind the first
  // `bytes` of them.
  struct Range {
    CUdeviceptr at = 0;  // 0: none
    std::size_t bytes = 0;
    std::size_t addresses = 0;
    std::vector<std::pair<CUmemGenericAllocationHandle, std::size_t>> pieces;
  };

 public:
  // At once (brick_tree.h): a quarter of what the processor takes. The lists in hand were most of
  // the memory that building took, and fewer of them cost it little time.
  static constexpr std::uint64_t kFaces = 1U << 18;
  template <class T>
  class Array {
   public:
    explicit Array(OnCard& run) : run_(&run) {}
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    ~Array() { drop(); }
    T* data() { return data_; }
    const T* data() const { return data_; }
    std::size_t room() const { return room_; }
    T* resize(std::size_t n) {
      if (n > room_) {
        drop();
        take(n, n);
      }
      return data_;
    }
    // Keeps what is there. A large one grows where it is: to copy it would hold the old and the
    // new at once, and that was most of what building a large part took (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n <= room_ || !run_->ok()) {
        return data_;
      }
      if (range_.at != 0) {
        stretch(n);
        return data_;
      }
      T* old = data_;
      const std::size_t had = room_;
      if (n * sizeof(T) >= kLarge && run_->open(range_)) {
        data_ = reinterpret_cast<T*>(range_.at);
        stretch(n);
      } else {
        take(had == 0 ? n : std::max(n, had + had / 2), n);
      }
      if (old != nullptr && run_->ok()) {
        run_->check(cudaMemcpy(data_, old, had * sizeof(T), cudaMemcpyDeviceToDevice));
      }
      run_->give_back(old, had * sizeof(T));
      return data_;
    }

   private:
    static constexpr std::size_t kLarge = std::size_t{16} << 20;
    void drop() {
      if (range_.at != 0) {
        run_->close(range_);
      } else {
        run_->give_back(data_, room_ * sizeof(T));
      }
      data_ = nullptr;
      room_ = 0;
    }
    void stretch(std::size_t n) {
      run_->stretch(range_, n * sizeof(T));
      room_ = range_.bytes / sizeof(T);
    }
    void take(std::size_t want, std::size_t need) {
      std::size_t bytes = want * sizeof(T);
      data_ = static_cast<T*>(run_->take(bytes, need * sizeof(T)));
      room_ = data_ == nullptr ? 0 : bytes / sizeof(T);
    }
    OnCard* run_;
    T* data_ = nullptr;
```
*… 214 more lines: [src/gpu/brick_engine.cu:113-406](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:113)*
<!-- context:end -->

## Connections
- [[dot-Array()_3]] - `references` [EXTRACTED]
- [[dot-OnCard()]] - `method` [EXTRACTED]
- [[dot-add()_20]] - `method` [EXTRACTED]
- [[dot-check()]] - `method` [EXTRACTED]
- [[dot-close()_1]] - `method` [EXTRACTED]
- [[dot-copy()_4]] - `method` [EXTRACTED]
- [[dot-empty()_1]] - `method` [EXTRACTED]
- [[dot-fail()_6]] - `method` [EXTRACTED]
- [[dot-give_back()_1]] - `method` [EXTRACTED]
- [[dot-limit()]] - `method` [EXTRACTED]
- [[dot-live()]] - `method` [EXTRACTED]
- [[dot-ok()_1]] - `method` [EXTRACTED]
- [[dot-open()_1]] - `method` [EXTRACTED]
- [[dot-operator=()_5]] - `method` [EXTRACTED]
- [[dot-put()_5]] - `method` [EXTRACTED]
- [[dot-read()_5]] - `method` [EXTRACTED]
- [[dot-room()_4]] - `method` [EXTRACTED]
- [[dot-rounded()_1]] - `method` [EXTRACTED]
- [[dot-stretch()_2]] - `method` [EXTRACTED]
- [[dot-take()_6]] - `method` [EXTRACTED]
- [[dot-why()_1]] - `method` [EXTRACTED]
- [[dot-~OnCard()]] - `method` [EXTRACTED]
- [[Array]] - `contains` [EXTRACTED]
- [[Driver]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Range_1]] - `contains` [EXTRACTED]
- [[asked__1]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[driver_]] - `defines` [EXTRACTED]
- [[in_portions]] - `defines` [EXTRACTED]
- [[kFaces_1]] - `defines` [EXTRACTED]
- [[kKept]] - `defines` [EXTRACTED]
- [[kUsedUp]] - `defines` [EXTRACTED]
- [[kept__1]] - `defines` [EXTRACTED]
- [[multimap]] - `references` [EXTRACTED]
- [[size_t_68]] - `references` [EXTRACTED]
- [[string_20]] - `references` [EXTRACTED]
- [[uint64_t_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89