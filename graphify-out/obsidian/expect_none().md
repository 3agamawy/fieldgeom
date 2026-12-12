---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L206"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# expect_none()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:206](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:206)

```cpp
void expect_none(const Tally& t, const std::string& name) {
  EXPECT_GT(t.points, 0U) << name;
  EXPECT_EQ(t.unlike, 0U) << name;
  EXPECT_EQ(t.other_side, 0U) << name;
  EXPECT_EQ(t.not_there, 0U) << name;
  EXPECT_EQ(t.wide, 0U) << name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[Tally]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[string_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279