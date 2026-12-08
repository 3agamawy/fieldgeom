---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:315](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:315)

```text
class Engine final : public BrickEngine {
 public:
  explicit Engine(int device)
      : device_(device),
        tree_(run_),
        faces_(run_),
        curves_(run_),
        uses_(run_),
        face_at_(run_),
        fine_(run_),
        again_(run_),
        again_count_(run_),
        placed_(run_),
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
    view_.fine = nullptr;
    if (b.tables != nullptr) {
      keep(*b.tables);
    }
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
    keep(tables);
    run_.empty();
    return ready();
  }

  // The others keep the bricks. This one knows where they stand.
  bool stand(std::vector<std::shared_ptr<BrickEngine>> solids, std::span<const Place> places) {
    std::vector<Placed> all;
    for (const Place& p : places) {
      const auto* from = p.solid < solids.size() ? static_cast<Engine*>(solids[p.solid].get()) : nullptr;
      if (from == nullptr || from->device_ != device_ || from->places_ != 1) {
        run_.fail("a place without a solid of this card");
        return false;
      }
      all.push_back(brep::brick::placed(from->view_, p.at, p.box));
    }
    if (all.empty()) {
      run_.fail("there is no solid");
      return false;
    }
    if (all.size() == 1 && all[0].still != 0) {
      alone_ = true;
      view_ = all[0].view;
    }
    solids_ = std::move(solids);
    return ready(all);
  }
  int card() const { return device_; }

  std::string device() const override { return name_; }
  const std::string& why() const { return run_.why(); }

  bool copy(brep::Bricks& out, std::string& why) override {
```
*… 188 more lines: [src/gpu/brick_engine.cu:315-582](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:315)*
<!-- context:end -->

## Connections
- [[dot-Engine()]] - `method` [EXTRACTED]
- [[dot-card()]] - `method` [EXTRACTED]
- [[dot-copy()_2]] - `method` [EXTRACTED]
- [[dot-device()_1]] - `method` [EXTRACTED]
- [[dot-evaluate()_2]] - `method` [EXTRACTED]
- [[dot-in_pieces()]] - `method` [EXTRACTED]
- [[dot-keep()_1]] - `method` [EXTRACTED]
- [[dot-load()_1]] - `method` [EXTRACTED]
- [[dot-make()]] - `method` [EXTRACTED]
- [[dot-none_again()]] - `method` [EXTRACTED]
- [[dot-ready()]] - `method` [EXTRACTED]
- [[dot-score()_1]] - `method` [EXTRACTED]
- [[dot-solids()_1]] - `method` [EXTRACTED]
- [[dot-stand()]] - `method` [EXTRACTED]
- [[dot-use()_2]] - `method` [EXTRACTED]
- [[dot-why()]] - `method` [EXTRACTED]
- [[dot-~Engine()]] - `method` [EXTRACTED]
- [[Answer]] - `references` [EXTRACTED]
- [[Array]] - `references` [EXTRACTED]
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `inherits` [EXTRACTED]
- [[CurveT]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[Fine_2]] - `references` [EXTRACTED]
- [[OnCard]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Placed_3]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[again_]] - `defines` [EXTRACTED]
- [[again_count_]] - `defines` [EXTRACTED]
- [[alone_]] - `defines` [EXTRACTED]
- [[answers_]] - `defines` [EXTRACTED]
- [[best_]] - `defines` [EXTRACTED]
- [[body_]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[counts_]] - `defines` [EXTRACTED]
- [[curves_]] - `defines` [EXTRACTED]
- [[face_at_]] - `defines` [EXTRACTED]
- [[faces__1]] - `defines` [EXTRACTED]
- [[fine_]] - `defines` [EXTRACTED]
- [[kBatch]] - `defines` [EXTRACTED]
- [[kOpenRoom]] - `defines` [EXTRACTED]
- [[name_]] - `defines` [EXTRACTED]
- [[nearest_]] - `defines` [EXTRACTED]
- [[open_]] - `defines` [EXTRACTED]
- [[placed_]] - `defines` [EXTRACTED]
- [[places__1]] - `defines` [EXTRACTED]
- [[points_]] - `defines` [EXTRACTED]
- [[poses_]] - `defines` [EXTRACTED]
- [[run_]] - `defines` [EXTRACTED]
- [[said_]] - `defines` [EXTRACTED]
- [[shared_ptr_6]] - `references` [EXTRACTED]
- [[size_t_22]] - `references` [EXTRACTED]
- [[string_55]] - `references` [EXTRACTED]
- [[tree_]] - `defines` [EXTRACTED]
- [[uses_]] - `defines` [EXTRACTED]
- [[vector_12]] - `references` [EXTRACTED]
- [[view_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131