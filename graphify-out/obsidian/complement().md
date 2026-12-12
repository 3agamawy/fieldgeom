---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# complement()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:74)

```cpp
Set complement(const Set& x) {
  Set s;
  s.sure = x.sure;
  double from = -kInf;
  for (int i = 0; i < x.n; ++i) {
    s.add(from, x.a[i]);
    from = x.b[i];
  }
  s.add(from, kInf);
  return s;
}
```
<!-- context:end -->

## Connections
- [[Set]] - `references` [EXTRACTED]
- [[follow()_2]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249