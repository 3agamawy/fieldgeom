---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# Array

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:129](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:129)

```text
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
    std::size_t room_ = 0;
    Range range_;
  };
```
<!-- context:end -->

## Connections
- [[dot-Array()_3]] - `method` [EXTRACTED]
- [[dot-data()_2]] - `method` [EXTRACTED]
- [[dot-drop()_1]] - `method` [EXTRACTED]
- [[dot-grow()_5]] - `method` [EXTRACTED]
- [[dot-operator=()_4]] - `method` [EXTRACTED]
- [[dot-put()_4]] - `references` [EXTRACTED]
- [[dot-resize()_1]] - `method` [EXTRACTED]
- [[dot-room()_3]] - `method` [EXTRACTED]
- [[dot-stretch()_1]] - `method` [EXTRACTED]
- [[dot-take()_4]] - `method` [EXTRACTED]
- [[dot-~Array()]] - `method` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[OnCard]] - `contains` [EXTRACTED]
- [[Range_1]] - `references` [EXTRACTED]
- [[kLarge]] - `defines` [EXTRACTED]
- [[range_]] - `defines` [EXTRACTED]
- [[run__1]] - `defines` [EXTRACTED]
- [[size_t_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89