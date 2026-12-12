---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 153"
location: "L1419"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1419](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1419)

```cpp
  // The first places lie on the freeform faces, spread evenly over their leaves. The next ones are
  // the middles of the corners of the other faces, spread evenly over those faces. The others are
  // spread over the box. From the middles and the box the walks begin beside the surface nearest
  // to them.
  bool look(std::size_t i, Vec3& where) const {
    Vec3 at;
    Vec3 way;
    if (i < on_faces_) {
      std::size_t leaf = (2 * i + 1) * leaves_ / (2 * on_faces_);
      std::size_t f = 0;
      while (leaf >= faces_[f]->leaves()) {
        leaf -= faces_[f++]->leaves();
      }
      if (!faces_[f]->middle(leaf, at, way)) {
        return false;
      }
    } else {
      Vec3 p;
      if (i < on_faces_ + on_exact_) {
        p = exact_[(2 * (i - on_faces_) + 1) * exact_.size() / (2 * on_exact_)];
      } else {
        const auto n = static_cast<double>(i - on_faces_ - on_exact_ + 1);
        const auto part = [n](double step) { return 0.5 + n * step - std::floor(0.5 + n * step); };
        const Vec3 d = box_.hi - box_.lo;
        p = box_.lo + Vec3{part(0.8191725133961645) * d.x, part(0.6710436067037893) * d.y,
                           part(0.5497004779019703) * d.z};
      }
      const FaceSetSample s = set_.eval(p, {true, false, false, false});
      if (!s.has_closest) {
        return false;
      }
      at = s.closest.mid();
      const double length = norm(p - at);
      // A middle on the surface itself: away from it is where the distance grows.
      way = length > 0.0 ? (p - at) / length : s.gradient;
      if (!(norm(way) > 0.5)) {
        return false;
      }
    }
    const double off = 1e-3 * size_;
    return walk(at + off * way, where) || walk(at - off * way, where) ||
           one_side(at, way, off, where);
  }
```
<!-- context:end -->

## Connections
- [[dot-found()]] - `calls` [EXTRACTED]
- [[dot-leaf()_3]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-one_side()]] - `calls` [EXTRACTED]
- [[dot-walk()]] - `calls` [EXTRACTED]
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153