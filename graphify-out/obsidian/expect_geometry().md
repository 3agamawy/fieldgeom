---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Checks"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Checks
---

# expect_geometry()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:157](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:157)

```cpp
// `lenient`: an expected item the reader never reached is not a fault (damaged files).
template <class Item>
void expect_geometry(const std::vector<Item>& items, const std::vector<XGeo>& want,
                     const char* what, bool lenient) {
  const auto index = by_entity(items);
  for (const XGeo& x : want) {
    const std::string tag = std::string(what) + " #" + std::to_string(x.id);
    auto it = index.find(x.id);
    if (it == index.end()) {
      if (!lenient) ADD_FAILURE() << tag << " is missing";
      continue;
    }
    const Item& g = items[it->second];
    EXPECT_STREQ(fg::brep::to_string(g.kind), x.kind) << tag;
    if (!fg::brep::is_exact(g.kind)) continue;
    expect_vec(g.frame.origin, x.o, tag + " origin");
    if (!is_zero(x.x)) expect_vec(g.frame.x, x.x, tag + " x");
    if (!is_zero(x.y)) expect_vec(g.frame.y, x.y, tag + " y");
    if (!is_zero(x.z)) expect_vec(g.frame.z, x.z, tag + " z");
    for (std::size_t k = 0; k < 2; ++k) {
      EXPECT_TRUE(within_ulp(g.params[k], x.params[k], 0.0))
          << tag << " parameter " << k << ": got " << g.params[k] << ", want " << x.params[k];
    }
  }
}
```
<!-- context:end -->

## Connections
- [[XGeo]] - `references` [EXTRACTED]
- [[by_entity()]] - `calls` [EXTRACTED]
- [[expect_part()]] - `calls` [EXTRACTED]
- [[expect_vec()]] - `calls` [EXTRACTED]
- [[is_zero()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]
- [[within_ulp()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Checks