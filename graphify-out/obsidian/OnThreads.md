---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 44"
location: "L635"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_44
---

# OnThreads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:635](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:635)

```cpp
// Runs the steps of brick_tree.h on the processor's threads.
class OnThreads {
 public:
  static constexpr std::uint64_t kFaces = 1U << 20;  // at once (brick_tree.h)
  template <class T>
  class Array {
   public:
    explicit Array(OnThreads&) {}
    T* data() { return v_.data(); }
    const T* data() const { return v_.data(); }
    T* resize(std::size_t n) { return grow(n); }
    // The old and the new are held at once while it moves, so it grows by an eighth more than it
    // needs, not by what the library would take (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n > v_.size()) {
        if (n > v_.capacity()) {
          v_.reserve(std::max(n, v_.capacity() + v_.capacity() / 8));
        }
        v_.resize(n);
      }
      return v_.data();
    }
    std::vector<T>& all() { return v_; }

   private:
    std::vector<T> v_;
  };

  explicit OnThreads(unsigned threads) {
    for (unsigned i = 1; i < threads; ++i) {
      pool_.emplace_back([this] { wait_for_work(); });
    }
  }
  OnThreads(const OnThreads&) = delete;
  OnThreads& operator=(const OnThreads&) = delete;
  ~OnThreads() {
    {
      const std::lock_guard lock(mutex_);
      stop_ = true;
    }
    start_.notify_all();
    for (std::thread& t : pool_) {
      t.join();
    }
  }

  template <class F>
  void operator()(std::uint32_t n, const F& f) {
    const std::uint32_t grain =
        std::max<std::uint32_t>(1, n / (16 * static_cast<std::uint32_t>(pool_.size() + 1)));
    std::atomic<std::uint64_t> next{0};
    const auto work = [&] {
      for (std::uint64_t at = next.fetch_add(grain); at < n; at = next.fetch_add(grain)) {
        for (std::uint64_t i = at; i < std::min<std::uint64_t>(n, at + grain); ++i) {
          f(static_cast<std::uint32_t>(i));
        }
      }
    };
    if (pool_.empty() || n < 2) {
      work();
      return;
    }
    const std::function<void()> job = work;
    {
      const std::lock_guard lock(mutex_);
      job_ = &job;
      busy_ = pool_.size();
      ++round_;
    }
    start_.notify_all();
    work();
    std::unique_lock lock(mutex_);
    done_.wait(lock, [&] { return busy_ == 0; });
  }

  template <class T>
  T read(const T* at) const {
    return *at;
  }
  template <class T>
```
*… 41 more lines: [src/brep/bricks_build.cpp:634-754](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:634)*
<!-- context:end -->

## Connections
- [[dot-Array()_2]] - `references` [EXTRACTED]
- [[dot-OnThreads()]] - `method` [EXTRACTED]
- [[dot-copy()_2]] - `method` [EXTRACTED]
- [[dot-fail()_3]] - `method` [EXTRACTED]
- [[dot-ok()]] - `method` [EXTRACTED]
- [[dot-operator=()]] - `method` [EXTRACTED]
- [[dot-put()_2]] - `method` [EXTRACTED]
- [[dot-read()_1]] - `method` [EXTRACTED]
- [[dot-wait_for_work()]] - `method` [EXTRACTED]
- [[dot-~OnThreads()]] - `method` [EXTRACTED]
- [[Array_1]] - `contains` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[busy_]] - `defines` [EXTRACTED]
- [[condition_variable]] - `references` [EXTRACTED]
- [[done_]] - `defines` [EXTRACTED]
- [[function_9]] - `references` [EXTRACTED]
- [[job_]] - `defines` [EXTRACTED]
- [[kFaces]] - `defines` [EXTRACTED]
- [[mutex_9]] - `references` [EXTRACTED]
- [[mutex__8]] - `defines` [EXTRACTED]
- [[pool_]] - `defines` [EXTRACTED]
- [[round__1]] - `defines` [EXTRACTED]
- [[size_t_57]] - `references` [EXTRACTED]
- [[start_]] - `defines` [EXTRACTED]
- [[stop_]] - `defines` [EXTRACTED]
- [[string_118]] - `references` [EXTRACTED]
- [[thread_1]] - `references` [EXTRACTED]
- [[uint64_t_60]] - `references` [EXTRACTED]
- [[vector_136]] - `references` [EXTRACTED]
- [[why__2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_44