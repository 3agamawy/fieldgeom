---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:83)

```cpp
inline Jet evaluate(const Control* c, int du, int dv, double s, double t) {
  const Basis bu(du, s);
  const Basis bv(dv, t);
  constexpr Control kZero{0.0, 0.0, 0.0, 0.0};
  Jet out{kZero, kZero, kZero, kZero, kZero, kZero};
  for (int i = 0; i <= du; ++i) {
    Control row[3] = {kZero, kZero, kZero};
    for (int j = 0; j <= dv; ++j, ++c) {
      add(row[0], bv.b[0][j], *c);
      add(row[1], bv.b[1][j], *c);
      add(row[2], bv.b[2][j], *c);
    }
    add(out.at, bu.b[0][i], row[0]);
    add(out.u, bu.b[1][i], row[0]);
    add(out.uu, bu.b[2][i], row[0]);
    add(out.v, bu.b[0][i], row[1]);
    add(out.uv, bu.b[1][i], row[1]);
    add(out.vv, bu.b[0][i], row[2]);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Jet]] - `references` [EXTRACTED]
- [[add()]] - `calls` [EXTRACTED]
- [[low_point()]] - `calls` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116