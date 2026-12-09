---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 234"
location: "L799"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# build_bricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:799](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:799)

```cpp
std::shared_ptr<const Bricks> build_bricks(std::shared_ptr<const FaceSet> set,
                                           const BrickOptions& options) {
  const auto tables = brick_tables(*set, options);
  if (tables == nullptr) {
    return nullptr;
  }
  OnThreads run(std::max(1U, options.threads));
  brick::Tree<OnThreads> tree(run);
  auto out = std::make_shared<Bricks>();
  build_all(run, *tables, patches_of(*tables), tree, out->shape);
  if (!run.ok()) {
    return nullptr;
  }
  out->set = std::move(set);
  out->slack = tables->plan.slack;
  out->grid = std::move(tree.grid.all());
  out->nodes = std::move(tree.nodes.all());
  out->cells = std::move(tree.cells.all());
  out->words = std::move(tree.words.all());
  out->tables = tables;
  out->fine = std::make_shared<brick::Fine>(fine_of(
      *tables,
      {tables->faces.data(), tables->curves.data(), tables->uses.data(), tables->ends.data()},
      tables->face_at.data()));
  return out;
}
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[FaceSet_10]] - `references` [EXTRACTED]
- [[brick_tables()]] - `calls` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[bricks_of()_1]] - `calls` [INFERRED]
- [[build_all()]] - `calls` [INFERRED]
- [[expect_bricks()]] - `calls` [INFERRED]
- [[fine_of()]] - `calls` [INFERRED]
- [[patches_of()_1]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [INFERRED]
- [[shared_ptr_21]] - `references` [EXTRACTED]
- [[simulate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_234