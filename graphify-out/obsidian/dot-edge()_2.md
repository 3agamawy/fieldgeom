---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:174)

```cpp
  // As the loop runs it.
  void edge(const Edge& e, bool reversed) {
    const Curve none;
    const Curve& c = e.curve < m_.curves.size() ? m_.curves[e.curve] : none;
    const bool up = e.same_sense != reversed;
    put(static_cast<std::int64_t>(c.kind));
    if (e.v0 != e.v1 && e.v0 < m_.vertices.size() && e.v1 < m_.vertices.size()) {
      point(m_.vertices[reversed ? e.v1 : e.v0].point);
      point(m_.vertices[reversed ? e.v0 : e.v1].point);
    }
    if (c.kind == CurveKind::Line) return;
    curve(c, up);
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-face()_4]] - `calls` [EXTRACTED]
- [[dot-point()_3]] - `calls` [EXTRACTED]
- [[dot-put()_3]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Edge_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41