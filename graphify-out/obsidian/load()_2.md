---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:47)

```cpp
std::unique_ptr<Solid> load(const std::string& file) {
  auto s = std::make_unique<Solid>();
  s->file = file;
  s->result = import_step(file);
  EXPECT_EQ(s->result.parts.size(), 1U) << file;
  const fg::io::Part& part = s->result.parts.at(0);
  s->model = &part.model;
  s->set =
      FaceSet::build(part.model, 0, part.check.solids.at(0).measured_tolerance, s->diagnostics);
  s->cloud = face_cloud(part.model, 0, twin_of(file), 24);
  return s;
}
```
<!-- context:end -->

## Connections
- [[Solid_2]] - `references` [EXTRACTED]
- [[TEST()_36]] - `calls` [EXTRACTED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[string_110]] - `references` [EXTRACTED]
- [[twin_of()]] - `calls` [INFERRED]
- [[unique_ptr_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts