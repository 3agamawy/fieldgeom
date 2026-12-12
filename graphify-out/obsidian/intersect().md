---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# intersect()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:62)

```cpp
Set intersect(const Set& x, const Set& y) {
  Set s;
  s.sure = x.sure && y.sure;
  int i = 0;
  int j = 0;
  while (i < x.n && j < y.n) {
    s.add(std::max(x.a[i], y.a[j]), std::min(x.b[i], y.b[j]));
    (x.b[i] < y.b[j] ? i : j) += 1;
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[Set]] - `references` [EXTRACTED]
- [[follow()_2]] - `calls` [EXTRACTED]
- [[piece_spans()]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249