---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L250"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# .all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:250](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:250)

```cpp
  void all() {
    first_.assign(d_.edges.size(), kNoIndex);
    chains_.resize(d_.edges.size());
    for (const std::uint32_t index : d_.exact) {
      for (const TrimUse& u : d_.faces[index].trim) {
        if (first_[u.edge] == kNoIndex) {
          edge(u.edge);
        }
      }
    }
    Points points;
    for (std::uint32_t i = 0; i < d_.edges.size(); ++i) {
      if (first_[i] != kNoIndex) {
        edge_entries(i, points);
      }
    }
    for (const Point& p : points.all) {
      t_.entries.push_back(point(p));
    }
    for (const std::uint32_t index : d_.exact) {
      const PFace& f = d_.faces[index];
      if (f.free == nullptr) {
        face(f);
      }
      // A freeform face is a set of boxes: where one of them may be nearest, the reference is
      // asked.
      for (const Box3& part : f.parts) {
        t_.entries.push_back(use(box(brick::kRedo, part), {}, f.model_face));
      }
    }
    for (const std::uint32_t index : d_.boxes) {
      t_.entries.push_back(
          use(box(brick::kDark, d_.faces[index].box), {}, d_.faces[index].model_face));
    }
    for (std::uint32_t i = 0; i < t_.faces.size(); ++i) {
      const std::uint32_t name = t_.faces[i].name;
      t_.face_at.resize(std::max<std::size_t>(t_.face_at.size(), name + 1U), brick::kNoFace);
      t_.face_at[name] = i;
    }
    for_float32();
  }
```
<!-- context:end -->

## Connections
- [[dot-box()]] - `calls` [EXTRACTED]
- [[dot-edge()_3]] - `calls` [EXTRACTED]
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[dot-for_float32()]] - `calls` [EXTRACTED]
- [[dot-resize()]] - `calls` [EXTRACTED]
- [[dot-use()_4]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217