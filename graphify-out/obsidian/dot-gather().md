---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# .gather()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:174)

```cpp
  void gather(const Term& t, int sign, double grow, bool least, std::vector<Numbers>& to) const {
    if (t.op == Op::Negate) return gather(t.in[0], -sign, grow, least, to);
    if (t.op == Op::Grow) return gather(t.in[0], sign, grow + sign * t.by, least, to);
    if (t.op != Op::Leaf && (t.in.size() == 1 || ((t.op == Op::Min) == (sign > 0)) == least)) {
      for (const Term& i : t.in) gather(i, sign, grow, least, to);
      return;
    }
    to.push_back(count(t, sign, grow));
  }
```
<!-- context:end -->

## Connections
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[dot-gather()]] - `calls` [EXTRACTED]
- [[Counter_1]] - `method` [EXTRACTED]
- [[Numbers_1]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224