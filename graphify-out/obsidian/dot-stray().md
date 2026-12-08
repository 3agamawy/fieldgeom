---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L184"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .stray()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::stray` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:184](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:184)

```cpp
  // How far m is from the straight line between a and b: on the surface, and in scaled parameters.
  void stray(const Sample& a, const Sample& b, const Sample& m, double& on, double& flat) const {
    const double e[2] = {b.at[0] - a.at[0], b.at[1] - a.at[1]};
    const double d[2] = {m.at[0] - a.at[0], m.at[1] - a.at[1]};
    const auto rest = [&](double ee, double f, double g) {
      const double len = ee * e[0] * e[0] + 2.0 * f * e[0] * e[1] + g * e[1] * e[1];
      const double dot = ee * e[0] * d[0] + f * (e[0] * d[1] + e[1] * d[0]) + g * e[1] * d[1];
      const double part = len > 0.0 ? std::clamp(dot / len, 0.0, 1.0) : 0.0;
      const double r[2] = {d[0] - part * e[0], d[1] - part * e[1]};
      return std::sqrt(std::max(0.0, ee * r[0] * r[0] + 2.0 * f * r[0] * r[1] + g * r[1] * r[1]));
    };
    on = rest(m.e, m.f, m.g);
    flat = rest(f_.scale_[0] * f_.scale_[0], 0.0, f_.scale_[1] * f_.scale_[1]);
  }
```
<!-- context:end -->

## Connections
- [[dot-simplify()]] - `calls` [EXTRACTED]
- [[dot-walk()_2]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Sample_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155