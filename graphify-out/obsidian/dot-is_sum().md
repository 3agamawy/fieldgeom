---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 169"
location: "L297"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# .is_sum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:297](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:297)

```cpp
  // A leaf or an offset is a sum: it needs brackets behind a minus.
  static bool is_sum(const Term& t, bool exact) {
    if (t.op == Op::Grow) return true;
    if (t.op != Op::Leaf) return false;
    return exact || !(t.kind == Kind::Box || t.kind == Kind::Cylinder || t.kind == Kind::Cone);
  }
```
<!-- context:end -->

## Connections
- [[dot-write()_1]] - `calls` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169