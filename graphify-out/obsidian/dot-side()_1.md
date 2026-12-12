---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L527"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:527](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:527)

```cpp
  // ---- 6. the side of the material, asked of the field
  void side(std::uint32_t g, RoundFeature& f) {
    const Wall& wall = walls_[g];
    const Round& round = wall.round;
    if (!wall.has_reach || !wall.exact) return;
    const double w = 0.5 * (wall.lo + wall.hi);
    const double rho = round.radius(w);
    if (!(rho > tol_)) return;
    const double step = std::min(std::max(16.0 * tol_, 1e-4 * rho), 0.25 * rho);
    for (int i = 0; i < kSectors; ++i) {
      const double angle = (i + kOffSeam) * kTurn / kSectors;
      if (!on(wall.faces, round.at(w, rho, angle))) continue;
      asked_ += 2;
      const brep::FaceSetSample in = set_.eval(round.at(w, rho - step, angle));
      const brep::FaceSetSample out = set_.eval(round.at(w, rho + step, angle));
      const auto solid = [](const brep::FaceSetSample& s) {
        return s.upper_ok && s.value.hi() < 0.0 ? 1 : s.lower_ok && s.value.lo() > 0.0 ? -1 : 0;
      };
      const int inner = solid(in);
      const int outer = solid(out);
      if (inner == 0 || outer == 0) return;  // the field cannot tell here: the file stands
      const bool field_says_material = inner > 0 && outer < 0;
      const bool field_says_void = inner < 0 && outer > 0;
      if ((wall.material && field_says_material) || (!wall.material && field_says_void)) return;
      if (f.state == Recognition::Recognized) f.state = Recognition::Ambiguous;
      f.reason = "the side of the material in the file and the sign of the field disagree";
      return;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-on()]] - `calls` [EXTRACTED]
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238