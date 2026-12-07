---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L448"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .write()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:448](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:448)

```cpp
  // Writes the list of a cell. False: it cannot be written, or takes too much work.
  bool write(const Vec3& c, double H, const Lists& lists, double reach) {
    words.clear();
    ends_.clear();
    count = cost = 0;
    c_ = c;
    D_ = reach;
    error = distance_error(H, D_, 0.0);
    for (const FaceRef& ref : lists.faces) {
      if (!face(ref, lists, H)) {
        return false;
      }
    }
    for (const std::uint32_t index : lists.edges) {
      edge_entry(index, lists, H);
    }
    for (const End& end : ends_) {
      if (!end.beaten && !lists.corners.beats(c_, end.x)) {
        head(brick::kPoint, 0, 0, end.face);
        put(end.x - c_);
        put(end.normal);
        cost += 1;
      }
    }
    for (const std::uint32_t index : lists.dark) {
      box(brick::kDark, d_.faces[index].box, d_.faces[index].model_face);
    }
    error *= 1.0 + 1e-3;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-box()_1]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[dot-head()]] - `calls` [EXTRACTED]
- [[dot-put()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[distance_error()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89