---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 340"
location: "L1332"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_340
---

# CrossingSearch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1332](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1332)

```cpp
// Does the surface of a solid pass through itself? Moves away from the surface, from places on both
// sides of it, in steps that are shorter than what is clear. So no surface is crossed on the way,
// and in the boundary of a solid every place on it is on the same side. When two places say
// otherwise, or a place outside the box of the solid says that it is inside, this is no such
// boundary.
class CrossingSearch {
 public:
  explicit CrossingSearch(const FaceSet& set) : set_(set), box_(set.info().bounds) {
    size_ = norm(box_.hi - box_.lo);
  }

  bool found(Vec3& where) {
    for (const PFace& f : set_.data().faces) {
      if (f.free != nullptr) {
        faces_.push_back(f.free.get());
        leaves_ += f.free->leaves();
      }
    }
    on_faces_ = std::min<std::size_t>(96, leaves_);
    // The places are handed out in order, and the first one that finds a crossing counts. So the
    // answer does not depend on the number of threads.
    const std::size_t places = on_faces_ + 48;
    std::vector<Vec3> at(places);
    std::atomic<std::size_t> next{0};
    std::atomic<std::size_t> first{places};
    const auto work = [&] {
      for (std::size_t i = next++; i < first; i = next++) {
        if (look(i, at[i])) {
          std::size_t seen = first;
          while (i < seen && !first.compare_exchange_weak(seen, i)) {
          }
        }
      }
    };
    std::vector<std::thread> pool;
    for (unsigned t = 1; t < std::thread::hardware_concurrency(); ++t) {
      pool.emplace_back(work);
    }
    work();
    for (std::thread& t : pool) {
      t.join();
    }
    if (first < places) {
      where = at[first];
    }
    return first < places;
  }

 private:
  // The first places lie on the freeform faces, spread evenly over their leaves. The others are
  // spread over the box, and the walks begin beside the surface nearest to them.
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
      const auto n = static_cast<double>(i - on_faces_ + 1);
      const auto part = [n](double step) { return 0.5 + n * step - std::floor(0.5 + n * step); };
      const Vec3 d = box_.hi - box_.lo;
      const Vec3 p = box_.lo + Vec3{part(0.8191725133961645) * d.x, part(0.6710436067037893) * d.y,
                                    part(0.5497004779019703) * d.z};
      const FaceSetSample s = set_.eval(p, {true, false, false, false});
      at = s.closest.mid();
      const double length = norm(p - at);
      if (!s.has_closest || !(length > 0.0)) {
        return false;
      }
      way = (p - at) / length;
    }
    const double off = 1e-3 * size_;
    return walk(at + off * way, where) || walk(at - off * way, where);
  }
```
*… 43 more lines: [src/brep/face_set_build.cpp:1327-1449](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1327)*
<!-- context:end -->

## Connections
- [[dot-CrossingSearch()]] - `method` [EXTRACTED]
- [[dot-found()]] - `method` [EXTRACTED]
- [[dot-look()]] - `method` [EXTRACTED]
- [[dot-walk()]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSet_5]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[box__1]] - `defines` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[faces__3]] - `defines` [EXTRACTED]
- [[leaves__1]] - `defines` [EXTRACTED]
- [[on_faces_]] - `defines` [EXTRACTED]
- [[size__4]] - `defines` [EXTRACTED]
- [[size_t_41]] - `references` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_340