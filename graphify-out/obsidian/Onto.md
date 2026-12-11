---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 375"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_375
---

# Onto

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:102](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:102)

```cpp
// ------------------------------------------------------------------------------ the primitives
// The motions that leave a shape where it is.
enum class Onto : std::uint8_t {
  AnyTurn,   // a sphere: every turn about its centre
  AboutZ,    // round about its own z
  HalfTurn,  // a box: a half turn about one of its own axes. Its faces change places.
  Along      // a plane: a turn about its normal and a move along itself
};
```
<!-- context:end -->

## Connections
- [[AboutZ]] - `case_of` [EXTRACTED]
- [[Along_1]] - `case_of` [EXTRACTED]
- [[AnyTurn]] - `case_of` [EXTRACTED]
- [[HalfTurn]] - `case_of` [EXTRACTED]
- [[Primitive]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_375