---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 114"
location: "L253"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
---

# Reference

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:253](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:253)

```cpp
class Reference final : public Evaluator {
 public:
  Reference(std::shared_ptr<const Program> program, unsigned threads)
      : program_(std::move(program)), threads_(std::max(1U, threads)) {}

  void eval(std::span<const Vec3> points, const EvalOptions& options,
            std::span<Sample> out) const override {
    const std::size_t n = std::min(points.size(), out.size());
    // Each thread takes one stretch of the batch. A point's result depends on nothing but the
    // point, so how the batch is split cannot change it.
    const std::size_t parts = std::min<std::size_t>(threads_, std::max<std::size_t>(n, 1));
    const auto work = [&](std::size_t part) {
      Scratch scratch;
      for (std::size_t i = n * part / parts; i < n * (part + 1) / parts; ++i) {
        out[i] = evaluate_with(*program_, points[i], options, false, scratch).sample;
      }
    };
    std::vector<std::thread> pool;
    for (std::size_t part = 1; part < parts; ++part) {
      pool.emplace_back(work, part);
    }
    work(0);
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
- [[dot-eval()_3]] - `method` [EXTRACTED]
- [[dot-range()_2]] - `method` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[program_]] - `defines` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[threads_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114