---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# must()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:47)

```cpp
// Applies the commands, which must be accepted.
void must(Shape& shape, std::vector<Command> commands) {
  fg::Diagnostics found;
  ASSERT_TRUE(fg::graph::apply(shape, commands, found))
      << (found.items().empty() ? "" : found.items()[0].message);
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Command]] - `references` [EXTRACTED]
- [[Shape_13]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[block_with_hole()_1]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[plate_with_two_holes()]] - `calls` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds