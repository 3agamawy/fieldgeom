---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L229"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# prepare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:229](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:229)

```cpp
Tape prepare(const compile::Program& program) {
  Tape out;
  out.tape = program.tape;
  out.pieces.reserve(program.leaves.size());
  for (const compile::Leaf& leaf : program.leaves) {
    Piece p;
    p.kind = leaf.kind;
    p.params = leaf.params;
    if (!leaf.place.identity) {
      for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) p.m[i][j] = leaf.place.to_local.m[i][j].mid();
      }
      p.c[0] = leaf.place.to_local.c.x.mid();
      p.c[1] = leaf.place.to_local.c.y.mid();
      p.c[2] = leaf.place.to_local.c.z.mid();
    }
    out.pieces.push_back(p);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Tape]] - `references` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249