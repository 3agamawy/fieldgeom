---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .PatchTracer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::PatchTracer` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:75)

```cpp
  PatchTracer(PatchFace& f, double sense, double tolerance) : f_(f), s_(f.surface_), sense_(sense) {
    const Vec3 size = f.box_.hi - f.box_.lo;
    near_ = 4.0 * tolerance + 1e-7 * (1.0 + norm(size)) + s_.error;
    lo_[0] = s_.ku.front();
    hi_[0] = s_.ku.back();
    lo_[1] = s_.kv.front();
    hi_[1] = s_.kv.back();
    for (const int k : {0, 1}) {
      closed_[k] = true;
      for (int i = 0; i <= 16 && closed_[k]; ++i) {
        closed_[k] = norm(at_side(k, lo_[k], i / 16.0) - at_side(k, hi_[k], i / 16.0)) <= near_;
      }
      for (const int side : {0, 1}) {
        const double at = side == 0 ? lo_[k] : hi_[k];
        double wide = 0.0;
        for (int i = 1; i <= 16; ++i) {
          wide = std::max(wide, norm(at_side(k, at, i / 16.0) - at_side(k, at, 0.0)));
        }
        point_[k][side] = wide <= 1e-6 * (1.0 + norm(size));
        if (!closed_[k] && !point_[k][side]) {
          f_.ends_ |= static_cast<std::uint8_t>(1 << (2 * k + side));
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-at_side()]] - `calls` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchFacebuild()]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_155