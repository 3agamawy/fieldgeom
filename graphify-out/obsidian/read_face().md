---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 136"
location: "L394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# read_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:394](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:394)

```cpp
void read_face(Line& line, Model& m) {
  Face f;
  Surface s;
  f.same_sense = !line.take("-");
  if (f.same_sense) line.need("+");
  if (line.take("plane")) {
    s.kind = SurfaceKind::Plane;
    const Vec3 n = line.vector("n=");
    const double d = line.number("d=");
    s.frame = line.frame(d * n, n);
  } else if (line.take("bspline")) {
    read_bspline(line, m, s);
  } else if (line.take("revolution")) {
    read_swept(line, m, s, true);
  } else if (line.take("extrusion")) {
    read_swept(line, m, s, false);
  } else if (line.take("sphere")) {
    s.kind = SurfaceKind::Sphere;
    s.frame.origin = line.vector("o=");
    s.params[0] = line.number("r=");
    if (!(s.params[0] > 0.0)) line.fail();
  } else {
    s.kind = line.take("cylinder") ? SurfaceKind::Cylinder
             : line.take("cone")   ? SurfaceKind::Cone
             : line.take("torus")  ? SurfaceKind::Torus
                                   : SurfaceKind::Unsupported;
    if (s.kind == SurfaceKind::Unsupported) return line.fail();
    const Vec3 o = line.vector("o=");
    const Vec3 z = line.vector("z=");
    s.frame = line.frame(o, z);
    s.params[0] = line.number(s.kind == SurfaceKind::Torus ? "R=" : "r=");
    if (s.kind == SurfaceKind::Torus) {
      s.params[1] = line.number("r=");
      if (!(s.params[1] > 0.0 && s.params[1] < s.params[0])) line.fail();
    } else if (s.kind == SurfaceKind::Cone) {
      s.params[1] = line.number("angle=") / kDegrees;
      if (!(s.params[0] >= 0.0 && s.params[1] > 0.0 && s.params[1] < 90.0 / kDegrees)) line.fail();
    } else if (!(s.params[0] > 0.0)) {
      line.fail();
    }
  }
  line.need(":");
  while (line.good() && !line.done()) {
    Loop l;
    while (line.good() && !line.done() && !line.take("|")) {
      if (line.take("V")) {
        l.vertex = line.index("", m.vertices.size());
      } else {
        const bool reversed = line.take("-");
        l.coedges.push_back({line.index("E", m.edges.size()), reversed});
      }
    }
    if (l.coedges.empty() == (l.vertex == kNoIndex)) line.fail();  // one of the two
    f.loops.push_back(std::move(l));
  }
  f.surface = static_cast<std::uint32_t>(m.surfaces.size());
  m.surfaces.push_back(s);
  m.faces.push_back(std::move(f));
}
```
<!-- context:end -->

## Connections
- [[Line]] - `references` [EXTRACTED]
- [[Model_10]] - `references` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_bspline()]] - `calls` [EXTRACTED]
- [[read_equation()]] - `calls` [EXTRACTED]
- [[read_swept()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136