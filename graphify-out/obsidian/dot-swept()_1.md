---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L204"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .swept()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:204](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:204)

```cpp
  // The curve a surface of revolution or extrusion sweeps, as it runs.
  void swept(const Curve& c) {
    put(static_cast<std::int64_t>(c.kind));
    if (c.kind == CurveKind::Line) {
      // The file may name any point of the line. This is the one nearest to the part's own origin.
      const Vec3 x = c.frame.x / norm(c.frame.x);
      point(c.frame.origin + dot(frame_->origin - c.frame.origin, x) * x);
      direction(x);
      return;
    }
    curve(c, true);
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-point()_2]] - `calls` [EXTRACTED]
- [[dot-put()_3]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Curve_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41