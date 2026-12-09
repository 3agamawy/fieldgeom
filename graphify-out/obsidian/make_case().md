---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# make_case()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:125](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:125)

```cpp
std::unique_ptr<Case> make_case(const std::string& file, bool rewrite) {
  auto c = std::make_unique<Case>();
  c->name = file + (rewrite ? " as B-spline curves" : "");
  c->rewritten = rewrite;
  fg::io::ImportResult result = import_step(file);
  EXPECT_EQ(result.parts.size(), 1U) << file;
  if (result.parts.empty()) {
    return c;
  }
  c->model = result.parts[0].model;
  c->tolerance = result.parts[0].check.solids.at(0).measured_tolerance;
  if (rewrite) {
    as_splines(c->model);
    fg::Diagnostics found;
    c->tolerance = fg::brep::check(c->model, -1.0, found).solids.at(0).measured_tolerance;
  }
  c->set = FaceSet::build(c->model, 0, c->tolerance, c->diagnostics);
  c->twin = twin_of(file);
  EXPECT_NE(c->twin.root.v, 0U) << file << " has no twin";
  c->program = fg::compile::compile(c->twin.g, c->twin.root).program;
  c->cloud = face_cloud(c->model, 0, c->twin, 36);
  c->box = c->set->info().bounds;
  return c;
}
```
<!-- context:end -->

## Connections
- [[Case_1]] - `references` [EXTRACTED]
- [[as_splines()]] - `calls` [EXTRACTED]
- [[cases()_1]] - `calls` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[string_75]] - `references` [EXTRACTED]
- [[twin_of()]] - `calls` [INFERRED]
- [[unique_ptr_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34