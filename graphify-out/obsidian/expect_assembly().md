---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Generated-File Test Cases"
location: "L341"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Generated-File_Test_Cases
---

# expect_assembly()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:341](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:341)

```cpp
// Criterion 6: the occurrence tree and every transform.
void expect_assembly(const fg::io::ImportResult& r, const XFile& x) {
  std::map<std::string, const XOcc*> want;
  for (const XOcc& o : x.occurrences) want[o.path] = &o;
  std::set<std::string> seen;
  std::string root_name;
  fg::io::visit(r.assembly, 1000, [&](const fg::io::Placed& p) {
    if (p.path.empty()) root_name = r.assembly.components[p.component].name;
    std::string path = root_name;
    for (const auto* o : p.path) path += "/" + o->name;
    EXPECT_TRUE(seen.insert(path).second) << "occurrence " << path << " appears twice";
    auto it = want.find(path);
    if (it == want.end()) {
      ADD_FAILURE() << "unexpected occurrence " << path;
      return;
    }
    const fg::io::Component& c = r.assembly.components[p.component];
    const std::string part = c.part >= 0 ? r.parts[static_cast<std::size_t>(c.part)].name : "";
    EXPECT_EQ(part, it->second->part) << path;
    const auto& f = it->second->frame;
    const fg::Vec3 got[4] = {p.to_root.origin, p.to_root.x, p.to_root.y, p.to_root.z};
    for (std::size_t k = 0; k < 4; ++k) {
      const double tol = (k == 0 ? 100.0 : 1.0) * 1e-12;
      EXPECT_NEAR(got[k].x, f[3 * k], tol) << path << " vector " << k;
      EXPECT_NEAR(got[k].y, f[3 * k + 1], tol) << path << " vector " << k;
      EXPECT_NEAR(got[k].z, f[3 * k + 2], tol) << path << " vector " << k;
    }
  });
  for (const auto& [path, o] : want) EXPECT_TRUE(seen.count(path)) << "missing occurrence " << path;
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST_P()]] - `calls` [EXTRACTED]
- [[XFile]] - `references` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Generated-File_Test_Cases