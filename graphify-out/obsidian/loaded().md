---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# loaded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:61)

```cpp
const Loaded& loaded(const std::string& file) {
  static std::map<std::string, std::unique_ptr<Loaded>> cache;
  auto it = cache.find(file);
  if (it != cache.end()) {
    return *it->second;
  }
  auto l = std::make_unique<Loaded>();
  l->file = file;
  l->result = import_step(file);
  EXPECT_EQ(l->result.parts.size(), 1U) << file;
  if (l->result.parts.empty()) {
    return *(cache[file] = std::move(l));
  }
  const fg::io::Part& part = l->result.parts[0];
  l->model = &part.model;
  l->tolerance = part.check.solids.at(0).measured_tolerance;
  l->set = FaceSet::build(part.model, 0, l->tolerance, l->diagnostics);
  l->twin = twin_of(file);
  EXPECT_NE(l->twin.root.v, 0U) << file << " has no twin";
  l->program = fg::compile::compile(l->twin.g, l->twin.root).program;
  l->cloud = face_cloud(part.model, 0, l->twin, 36);
  l->box = l->set->info().bounds;
  return *(cache[file] = std::move(l));
}
```
<!-- context:end -->

## Connections
- [[Loaded]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data