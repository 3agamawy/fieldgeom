---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# unite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:45)

```cpp
Set unite(const Set& x, const Set& y) {
  Set s;
  s.sure = x.sure && y.sure;
  int i = 0;
  int j = 0;
  while (i < x.n || j < y.n) {
    if (j == y.n || (i < x.n && x.a[i] <= y.a[j])) {
      s.add(x.a[i], x.b[i]);
      ++i;
    } else {
      s.add(y.a[j], y.b[j]);
      ++j;
    }
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[Set]] - `references` [EXTRACTED]
- [[follow()_3]] - `calls` [EXTRACTED]
- [[piece_spans()]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249