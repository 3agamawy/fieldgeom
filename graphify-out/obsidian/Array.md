---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 184"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# Array

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:60)

```text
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
```
<!-- context:end -->

## Connections
- [[dot-Array()_3]] - `method` [EXTRACTED]
- [[dot-data()_2]] - `method` [EXTRACTED]
- [[dot-grow()_5]] - `method` [EXTRACTED]
- [[dot-operator=()_4]] - `method` [EXTRACTED]
- [[dot-put()_4]] - `references` [EXTRACTED]
- [[dot-resize()_1]] - `method` [EXTRACTED]
- [[dot-room()_3]] - `method` [EXTRACTED]
- [[dot-take()_4]] - `method` [EXTRACTED]
- [[dot-~Array()]] - `method` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[OnCard]] - `contains` [EXTRACTED]
- [[run__1]] - `defines` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184