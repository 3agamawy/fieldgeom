---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# OnCard

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:47)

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
    // Keeps what is there.
    T* grow(std::size_t n) {
      if (n > room_) {
        T* old = data_;
        const std::size_t had = room_;
        take(had == 0 ? n : std::max(n, had + had / 2), n);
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
    if (n != 0 && ok()) {
      step<<<(n + 255U) / 256U, 256>>>(f, n);
      check(cudaGetLastError());
    }
  }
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
    return copy(at, 1)[0];
  }
  template <class T>
  const T* put(Array<T>& to, const std::vector<T>& from) {
    T* at = to.resize(std::max<std::size_t>(1, from.size()));
    if (!from.empty() && ok()) {
      check(cudaMemcpy(at, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice));
    }
    return at;
  }
```
*… 68 more lines: [src/gpu/brick_engine.cu:45-192](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:45)*
<!-- context:end -->

## Connections
- [[dot-Array()_3]] - `references` [EXTRACTED]
- [[dot-OnCard()]] - `method` [EXTRACTED]
- [[dot-check()]] - `method` [EXTRACTED]
- [[dot-copy()_3]] - `method` [EXTRACTED]
- [[dot-empty()_1]] - `method` [EXTRACTED]
- [[dot-fail()_6]] - `method` [EXTRACTED]
- [[dot-give_back()]] - `method` [EXTRACTED]
- [[dot-ok()_1]] - `method` [EXTRACTED]
- [[dot-operator=()_4]] - `method` [EXTRACTED]
- [[dot-put()_4]] - `method` [EXTRACTED]
- [[dot-read()_4]] - `method` [EXTRACTED]
- [[dot-rounded()_1]] - `method` [EXTRACTED]
- [[dot-take()_4]] - `method` [EXTRACTED]
- [[dot-why()_1]] - `method` [EXTRACTED]
- [[dot-~OnCard()]] - `method` [EXTRACTED]
- [[Array]] - `contains` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[kKept]] - `defines` [EXTRACTED]
- [[kept_]] - `defines` [EXTRACTED]
- [[multimap]] - `references` [EXTRACTED]
- [[size_t_26]] - `references` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131