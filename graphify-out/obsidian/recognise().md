---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L630"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# recognise()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:630](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:630)

```cpp
RoundFeatures recognise(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set) {
  return Reader(model, solid, set).read();
}
```
<!-- context:end -->

## Connections
- [[23. Round features recognised on an imported part_1]] - `references` [INFERRED]
- [[dot-Reader()_1]] - `calls` [EXTRACTED]
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[Model_21]] - `references` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238