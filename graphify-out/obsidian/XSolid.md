---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# XSolid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:72)

```cpp
struct XSolid {
  std::uint64_t id;
  const char* name;
  // The box of its vertices and edges, from a fine sampling of the curves the file was written
  // from. Not given when a curve is written as something the generator does not know.
  bool has_box;
  XV3 box_min, box_max;
  std::vector<XShell> shells;
};
```
<!-- context:end -->

## Connections
- [[XPart]] - `references` [EXTRACTED]
- [[XShell]] - `references` [EXTRACTED]
- [[XV3]] - `references` [EXTRACTED]
- [[box_max]] - `defines` [EXTRACTED]
- [[box_min]] - `defines` [EXTRACTED]
- [[has_box]] - `defines` [EXTRACTED]
- [[id_10]] - `defines` [EXTRACTED]
- [[name_19]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[shells_3]] - `defines` [EXTRACTED]
- [[uint64_t_27]] - `references` [EXTRACTED]
- [[vector_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops