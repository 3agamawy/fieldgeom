---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L603"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:603](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:603)

```text
class Engine final : public BrickEngine {
 public:
  explicit Engine(int device, std::size_t limit = kNoLimit)
      : device_(device),
        tree_(run_),
        faces_(run_),
        curves_(run_),
        uses_(run_),
        face_at_(run_),
        fine_(run_),
        pieces_(run_),
        piece_tree_(run_),
        trim_sides_(run_),
        trim_nodes_(run_),
        again_(run_),
        again_count_(run_),
        saved_(run_),
        placed_(run_),
        points_(run_),
        answers_(run_),
        body_(run_),
        poses_(run_),
        kept_poses_(run_),
        said_(run_),
        nearest_(run_),
        best_(run_),
        counts_(run_),
        open_(run_),
        steps_(run_),
        edges_(run_),
        map_(run_),
        designs_(run_),
        said_design_(run_) {
    run_.limit(limit);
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
    view_.patches = {};
    if (b.tables != nullptr) {
      view_.patches = patches(*b.tables);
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
    run_.in_portions = !tables.pieces.empty();
    build_all(run_, tables, patches(tables), tree_, view_);
    run_.in_portions = false;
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
      freeform_ = freeform_ || from->freeform_;
      all.push_back(brep::brick::placed(from->view_, p.at, p.box));
    }
```
*… 320 more lines: [src/gpu/brick_engine.cu:603-1002](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:603)*
<!-- context:end -->

## Connections
- [[dot-Engine()]] - `method` [EXTRACTED]
- [[dot-ask_of()]] - `method` [EXTRACTED]
- [[dot-bytes()_2]] - `method` [EXTRACTED]
- [[dot-card()]] - `method` [EXTRACTED]
- [[dot-copy()_3]] - `method` [EXTRACTED]
- [[dot-designs()_1]] - `method` [EXTRACTED]
- [[dot-device()_1]] - `method` [EXTRACTED]
- [[dot-evaluate()_2]] - `method` [EXTRACTED]
- [[dot-in_pieces()]] - `method` [EXTRACTED]
- [[dot-keep()_2]] - `method` [EXTRACTED]
- [[dot-load()_3]] - `method` [EXTRACTED]
- [[dot-make()_1]] - `method` [EXTRACTED]
- [[dot-no_solids()]] - `method` [EXTRACTED]
- [[dot-none_again()]] - `method` [EXTRACTED]
- [[dot-patches()_1]] - `method` [EXTRACTED]
- [[dot-ready()]] - `method` [EXTRACTED]
- [[dot-score()_1]] - `method` [EXTRACTED]
- [[dot-score_of()]] - `method` [EXTRACTED]
- [[dot-solids()_1]] - `method` [EXTRACTED]
- [[dot-stand()]] - `method` [EXTRACTED]
- [[dot-swap()_1]] - `method` [EXTRACTED]
- [[dot-use()_6]] - `method` [EXTRACTED]
- [[dot-why()]] - `method` [EXTRACTED]
- [[dot-~Engine()]] - `method` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Answer_8]] - `references` [EXTRACTED]
- [[Array]] - `references` [EXTRACTED]
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `inherits` [EXTRACTED]
- [[CurveT]] - `references` [EXTRACTED]
- [[Edge_6]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[Fine_2]] - `references` [EXTRACTED]
- [[Formula_14]] - `references` [EXTRACTED]
- [[OnCard]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Piece_5]] - `references` [EXTRACTED]
- [[PieceNode]] - `references` [EXTRACTED]
- [[Placed_10]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Saved]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[TrimNode]] - `references` [EXTRACTED]
- [[TrimSide]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[View_17]] - `references` [EXTRACTED]
- [[again_]] - `defines` [EXTRACTED]
- [[again_count_]] - `defines` [EXTRACTED]
- [[alone_]] - `defines` [EXTRACTED]
- [[answers_]] - `defines` [EXTRACTED]
- [[best_]] - `defines` [EXTRACTED]
- [[body_]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[counts_]] - `defines` [EXTRACTED]
- [[curves_]] - `defines` [EXTRACTED]
- [[design_count_]] - `defines` [EXTRACTED]
- [[edges_]] - `defines` [EXTRACTED]
- [[face_at_]] - `defines` [EXTRACTED]
- [[faces_]] - `defines` [EXTRACTED]
- [[fine_]] - `defines` [EXTRACTED]
- [[freeform_]] - `defines` [EXTRACTED]
- [[kBatch]] - `defines` [EXTRACTED]
- [[kOpenRoom]] - `defines` [EXTRACTED]
- [[kept_]] - `defines` [EXTRACTED]
- [[kept_poses_]] - `defines` [EXTRACTED]
- [[map_]] - `defines` [EXTRACTED]
- [[most_steps_]] - `defines` [EXTRACTED]
- [[name_]] - `defines` [EXTRACTED]
- [[nearest_]] - `defines` [EXTRACTED]
- [[open_]] - `defines` [EXTRACTED]
- [[piece_tree_]] - `defines` [EXTRACTED]
- [[pieces_]] - `defines` [EXTRACTED]
- [[placed_]] - `defines` [EXTRACTED]
- [[places__1]] - `defines` [EXTRACTED]
- [[points_]] - `defines` [EXTRACTED]
- [[points_at_once_]] - `defines` [EXTRACTED]
- [[poses_]] - `defines` [EXTRACTED]
- [[poses_at_once_]] - `defines` [EXTRACTED]
- [[rims_]] - `defines` [EXTRACTED]
- [[run_]] - `defines` [EXTRACTED]
- [[said_]] - `defines` [EXTRACTED]
- [[said_design_]] - `defines` [EXTRACTED]
- [[saved_]] - `defines` [EXTRACTED]
- [[shared_ptr_30]] - `references` [EXTRACTED]
- [[size_t_56]] - `references` [EXTRACTED]
- [[span_29]] - `references` [EXTRACTED]
- [[step()_1]] - `references` [EXTRACTED]
- [[steps_]] - `defines` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]
- [[tree_]] - `defines` [EXTRACTED]
- [[trim_nodes_]] - `defines` [EXTRACTED]
- [[trim_sides_]] - `defines` [EXTRACTED]
- [[uses_]] - `defines` [EXTRACTED]
- [[vector_110]] - `references` [EXTRACTED]
- [[view_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132