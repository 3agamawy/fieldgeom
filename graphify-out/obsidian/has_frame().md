---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 138"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# has_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:176](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:176)

```cpp
// The kinds whose placement and numbers the reader holds.
bool has_frame(fg::brep::SurfaceKind k) { return fg::brep::is_exact(k); }
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[expect_geometry()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138