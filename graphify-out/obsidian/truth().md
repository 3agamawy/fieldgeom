---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# truth()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:90)

```cpp
Truth truth(const std::vector<RefPart>& parts, Vec3 p) {
  Truth t;
  t.value = kInf;
  t.second = kInf;
  Vec3 closest;
  for (std::size_t i = 0; i < parts.size(); ++i) {
    const Detail d = fg::eval::evaluate(*parts[i].program, p);
    EXPECT_TRUE(d.has_closest);
    if (d.sample.value < t.value) {
      t.second = t.value;
      t.value = d.sample.value;
      t.nearest = i;
      closest = d.closest.mid();
    } else {
      t.second = std::min(t.second, d.sample.value);
    }
  }
  t.margin = kInf;
  for (std::size_t i = 0; i < parts.size(); ++i) {
    if (i == t.nearest) continue;
    t.margin = std::min(t.margin, fg::eval::evaluate(*parts[i].program, closest).sample.value);
  }
  return t;
}
```
<!-- context:end -->

## Connections
- [[RefPart]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[Truth]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts