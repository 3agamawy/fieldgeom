---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 219"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:138](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:138)

```cpp
void report(const std::string& name, const Bricks& b, const Tally& t) {
  std::cout << "[ measured ] " << name << ": " << b.cells.size() << " cells, "
            << b.bytes() / 1048576.0 << " MB, " << 100.0 * t.redone / t.points << "% redone, "
            << 100.0 * t.unknown / t.points << "% unknown, largest error " << t.worst_error
            << " mm, largest bound " << t.worst_bound << " mm, used " << t.used << "\n";
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[TEST()_28]] - `calls` [EXTRACTED]
- [[Tally_2]] - `references` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219