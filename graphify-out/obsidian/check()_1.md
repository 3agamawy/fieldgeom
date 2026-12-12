---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 186"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgfingerprint.cpp]] · [apps/fg/fingerprint.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp:79)

```cpp
// One line. Empty when everything holds and `worst` is the largest difference, in mm.
std::string check(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set,
                  const brep::Fingerprint& print, double& worst) {
  std::mt19937_64 rng(1);
  const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
  for (int i = 0; i < 5; ++i) {
    if (brep::fingerprint(brep::in_frame(model, solid, any_place(rng)), 0).code != print.code) {
      return "another code after a move";
    }
  }
  if (!print.complete) return {};
  brep::Model read;
  std::string why;
  if (!brep::read_equation(print.equation, read, why)) return "the equation: " + why;
  Diagnostics found;
  const brep::ModelCheck checked = brep::check(read, -1.0, found);
  const auto equation = brep::FaceSet::build(read, 0, checked.solids[0].measured_tolerance, found);
  const Box3 box = set.info().bounds;
  const Vec3 size = box.hi - box.lo;
  int held = 0;
  for (int i = 0; i < 200; ++i) {
    const Vec3 p = 0.5 * (box.lo + box.hi) +
                   Vec3{0.8 * size.x * any(), 0.8 * size.y * any(), 0.8 * size.z * any()};
    const brep::FaceSetSample a = set.eval(p);
    const brep::FaceSetSample b = equation->eval(to_local(print.frame, p));
    if (!a.lower_ok || !a.upper_ok) continue;
    if (!b.lower_ok || !b.upper_ok) return "the equation has no distance where the engine has one";
    worst = std::max(worst, std::fabs(a.value.mid() - b.value.mid()));
    ++held;
  }
  if (held == 0) return "the engine has no distance to hold the equation against";
  return worst <= 1e-3 ? std::string() : "the equation is off by " + short_number(worst) + " mm";
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[FaceSet_7]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Fingerprint_3]] - `references` [EXTRACTED]
- [[Model_17]] - `references` [EXTRACTED]
- [[any_place()_1]] - `calls` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[fgfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[fingerprint_lines()]] - `calls` [EXTRACTED]
- [[short_number()]] - `calls` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]
- [[uint32_t_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186