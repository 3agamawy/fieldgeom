---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 138"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# expect_vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:160](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:160)

```cpp
void expect_vec(const fg::Vec3& got, const XV3& want, const std::string& what) {
  const double s = scale_of(want);
  EXPECT_TRUE(within_ulp(got.x, want.x, s) && within_ulp(got.y, want.y, s) &&
              within_ulp(got.z, want.z, s))
      << what << ": got (" << got.x << ", " << got.y << ", " << got.z << "), want (" << want.x
      << ", " << want.y << ", " << want.z << ")";
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[XV3]] - `references` [EXTRACTED]
- [[expect_geometry()]] - `calls` [EXTRACTED]
- [[expect_part()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[scale_of()]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[within_ulp()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138