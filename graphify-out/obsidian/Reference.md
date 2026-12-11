---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 313"
location: "L326"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# Reference

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:326](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:326)

```cpp
class Reference final : public Evaluator {
 public:
  Reference(std::shared_ptr<const Program> program, unsigned threads)
      : program_(std::move(program)), threads_(std::max(1U, threads)) {}

  void eval(std::span<const Vec3> points, const EvalOptions& options,
            std::span<Sample> out) const override {
    const std::size_t n = std::min(points.size(), out.size());
    // The threads take a few points at a time until none are left, so that one that met slow
    // points does not keep the others waiting. A point's result depends on nothing but the point,
    // so how the batch is shared cannot change it.
    constexpr std::size_t kFew = 16;
    const std::size_t parts =
        std::min<std::size_t>(threads_, std::max<std::size_t>((n + kFew - 1) / kFew, 1));
    std::atomic<std::size_t> next{0};
    const auto work = [&] {
      Scratch scratch;
      for (std::size_t from = next.fetch_add(kFew); from < n; from = next.fetch_add(kFew)) {
        for (std::size_t i = from; i < std::min(n, from + kFew); ++i) {
          out[i] = evaluate_with(*program_, points[i], options, false, scratch).sample;
        }
      }
    };
    std::vector<std::thread> pool;
    for (std::size_t part = 1; part < parts; ++part) {
      pool.emplace_back(work);
    }
    work();
    for (std::thread& t : pool) {
      t.join();
    }
  }

  void range(std::span<const Box3> boxes, std::span<Range> out) const override {
    const std::size_t n = std::min(boxes.size(), out.size());
    for (std::size_t i = 0; i < n; ++i) {
      const Interval r = field_range(*program_, IVec3(boxes[i]));
      out[i] = {r.lo(), r.hi()};
    }
  }

 private:
  std::shared_ptr<const Program> program_;
  unsigned threads_;
};
```
<!-- context:end -->

## Connections
- [[dot-Reference()]] - `method` [EXTRACTED]
- [[dot-eval()_5]] - `method` [EXTRACTED]
- [[dot-range()_4]] - `method` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[program_]] - `defines` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_24]] - `references` [EXTRACTED]
- [[threads__4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313