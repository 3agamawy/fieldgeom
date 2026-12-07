---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 28"
location: "L262"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:262](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:262)

```text
class Engine final : public BrickEngine {
 public:
  explicit Engine(int device)
      : device_(device),
        tree_(run_),
        points_(run_),
        answers_(run_),
        body_(run_),
        poses_(run_),
        said_(run_),
        nearest_(run_),
        best_(run_),
        counts_(run_),
        open_(run_) {
    use();
  }
  ~Engine() override { use(); }

  bool load(const brep::Bricks& b) {
    view_ = b.view();
    view_.grid = run_.put(tree_.grid, b.grid);
    view_.nodes = run_.put(tree_.nodes, b.nodes);
    view_.cells = run_.put(tree_.cells, b.cells);
    view_.words = run_.put(tree_.words, b.words);
    tree_.blocks = static_cast<unsigned>(b.nodes.size() / 8);
    tree_.cell_count = static_cast<unsigned>(b.cells.size());
    tree_.word_count = static_cast<unsigned>(b.words.size());
    return ready();
  }
  bool make(const brep::brick::Tables& tables, double& seconds) {
    run_.check(cudaDeviceSynchronize());
    const Clock::time_point start = Clock::now();
    build_all(run_, tables, tree_, view_);
    run_.check(cudaDeviceSynchronize());
    seconds = since(start);
    run_.empty();
    return ready();
  }

  std::string device() const override { return name_; }
  const std::string& why() const { return run_.why(); }

  bool copy(brep::Bricks& out, std::string& why) override {
    use();
    out.shape = view_;
    out.slack = view_.slack;
    out.grid = run_.copy(tree_.grid.data(), std::size_t{1} << (3 * view_.grid_level));
    out.nodes = run_.copy(tree_.nodes.data(), std::size_t{8} * tree_.blocks);
    out.cells = run_.copy(tree_.cells.data(), tree_.cell_count);
    out.words = run_.copy(tree_.words.data(), tree_.word_count);
    why = run_.why();
    return run_.ok();
  }

  bool evaluate(std::span<const Vec3> points, std::span<Answer> out, BrickTimes& times,
                std::string& why) override {
    use();
    const Clock::time_point start = Clock::now();
    times = {};
    const std::size_t n = std::min(points.size(), out.size());
    for (std::size_t at = 0; at < n && run_.ok(); at += kBatch) {
      const std::size_t count = std::min(kBatch, n - at);
      run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
                            cudaMemcpyHostToDevice));
      run_.check(cudaDeviceSynchronize());
      const Clock::time_point kernel = Clock::now();
      ask<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
          view_, reinterpret_cast<const double*>(points_.data()), answers_.data(),
          static_cast<unsigned>(count));
      run_.check(cudaGetLastError());
      run_.check(cudaDeviceSynchronize());
      times.kernel += since(kernel);
      run_.check(cudaMemcpy(out.data() + at, answers_.data(), count * sizeof(Answer),
                            cudaMemcpyDeviceToHost));
    }
    times.total = since(start);
    why = run_.why();
    return run_.ok();
  }

```
*… 88 more lines: [src/gpu/brick_engine.cu:262-429](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:262)*
<!-- context:end -->

## Connections
- [[dot-Engine()_1]] - `method` [EXTRACTED]
- [[dot-copy()_2]] - `method` [EXTRACTED]
- [[dot-device()_1]] - `method` [EXTRACTED]
- [[dot-evaluate()_2]] - `method` [EXTRACTED]
- [[dot-load()_1]] - `method` [EXTRACTED]
- [[dot-make()]] - `method` [EXTRACTED]
- [[dot-ready()]] - `method` [EXTRACTED]
- [[dot-score()_1]] - `method` [EXTRACTED]
- [[dot-use()_1]] - `method` [EXTRACTED]
- [[dot-why()]] - `method` [EXTRACTED]
- [[dot-~Engine()]] - `method` [EXTRACTED]
- [[Answer]] - `references` [EXTRACTED]
- [[Array]] - `references` [EXTRACTED]
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `inherits` [EXTRACTED]
- [[OnCard]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[answers_]] - `defines` [EXTRACTED]
- [[best_]] - `defines` [EXTRACTED]
- [[body_]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[counts_]] - `defines` [EXTRACTED]
- [[kBatch]] - `defines` [EXTRACTED]
- [[kOpenRoom]] - `defines` [EXTRACTED]
- [[name_]] - `defines` [EXTRACTED]
- [[nearest_]] - `defines` [EXTRACTED]
- [[open_]] - `defines` [EXTRACTED]
- [[points_]] - `defines` [EXTRACTED]
- [[poses_]] - `defines` [EXTRACTED]
- [[run__1]] - `defines` [EXTRACTED]
- [[said_]] - `defines` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]
- [[tree_]] - `defines` [EXTRACTED]
- [[view_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28