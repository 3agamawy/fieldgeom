---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 235"
location: "L754"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_235
---

# random_turn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:754](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:754)

```cpp
Turn random_turn(std::mt19937_64& rng, int kind) {
  Turn t;
  t.st.kind = fg::brep::CurveKind::Ellipse;
  t.st.frame = random_frame(rng, 20.0);
  t.st.a = between(rng, 0.5, 15.0);
  t.st.b = between(rng, 0.5, 15.0);
  t.u0 = between(rng, -kPi, kPi);
  t.st.d0 = {std::cos(t.u0), std::sin(t.u0)};
  switch (kind % 4) {
    case 0:
      t.st.sweep = fg::brep::Sweep::Minor;
      t.angle = kind % 8 == 0 ? between(rng, 1e-3, 0.1) : between(rng, 0.1, kPi - 1e-3);
      break;
    case 1:
      t.st.sweep = fg::brep::Sweep::Half;
      t.angle = kPi;
      break;
    case 2:
      t.st.sweep = fg::brep::Sweep::Major;
      t.angle = kind % 8 == 2 ? between(rng, 2.0 * kPi - 0.1, 2.0 * kPi - 1e-3)
                              : between(rng, kPi + 1e-3, 2.0 * kPi - 0.1);
      break;
    default:
      t.st.sweep = fg::brep::Sweep::Full;
      t.angle = 2.0 * kPi;
      break;
  }
  t.st.d1 = {std::cos(t.u0 + t.angle), std::sin(t.u0 + t.angle)};
  if (kind % 4 == 1) {
    t.st.d1 = {-t.st.d0.c, -t.st.d0.s};
  } else if (kind % 4 == 3) {
    t.st.d1 = t.st.d0;
  }
  return t;
}
```
<!-- context:end -->

## Connections
- [[TEST()_20]] - `calls` [EXTRACTED]
- [[Turn]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_7]] - `references` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_235