---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L337"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# read_swept()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:337](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:337)

```cpp
void read_swept(Line& line, Model& m, Surface& s, bool turned) {
  s.kind = turned ? SurfaceKind::Revolution : SurfaceKind::Extrusion;
  const Vec3 o = turned ? line.vector("o=") : Vec3{};
  const Vec3 z = line.vector("z=");
  s.frame = line.frame(o, z);
  line.need("curve=");
  Curve c;
  if (line.take("line")) {
    c.kind = CurveKind::Line;
    const Vec3 from = line.vector("o=");
    const Vec3 x = line.vector("x=");
    if (!line.good() || !(norm(x) > 0.5)) return line.fail();
    c.frame = line.frame(from, any_perpendicular(x / norm(x)), x / norm(x));
  } else if (line.take("spline")) {
    read_spline(line, m, c, nullptr);
  } else {
    read_conic(line, c, true);
  }
  if (!line.good()) return;
  s.curve = static_cast<std::uint32_t>(m.curves.size());
  m.curves.push_back(c);
}
```
<!-- context:end -->

## Connections
- [[Line]] - `references` [EXTRACTED]
- [[Model_19]] - `references` [EXTRACTED]
- [[Surface_14]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_conic()]] - `calls` [EXTRACTED]
- [[read_face()]] - `calls` [EXTRACTED]
- [[read_spline()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243