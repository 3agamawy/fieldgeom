---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Checks"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Checks
---

# expect_vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:140)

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
- [[string_33]] - `references` [EXTRACTED]
- [[within_ulp()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Checks