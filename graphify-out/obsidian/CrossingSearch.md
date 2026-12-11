---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 306"
location: "L1366"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# CrossingSearch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1366](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1366)

```cpp
// Does the surface of a solid pass through itself? Moves away from the surface, from places on both
// sides of it, in steps that are shorter than what is clear. So no surface is crossed on the way,
// and in the boundary of a solid every place on it is on the same side. When two places say
// otherwise, or a place outside the box of the solid says that it is inside, this is no such
// boundary. Nor is it when the two places beside one point of the surface, with nothing nearer
// than that point, are on the same side: there the surface lies on top of another piece of it,
// or inside the material.
class CrossingSearch {
 public:
  CrossingSearch(const FaceSet& set, const Model& model)
      : set_(set), model_(model), box_(set.info().bounds) {
    size_ = norm(box_.hi - box_.lo);
  }

  bool found(Vec3& where) {
    for (const PFace& f : set_.data().faces) {
      Vec3 middle;
      if (f.free != nullptr) {
        faces_.push_back(f.free.get());
        leaves_ += f.free->leaves();
      } else if (corner_middle(model_, f.model_face, middle)) {
        exact_.push_back(middle);
      }
    }
    on_faces_ = std::min<std::size_t>(96, leaves_);
    on_exact_ = std::min<std::size_t>(96, exact_.size());
    // The places are handed out in order, and the first one that finds a crossing counts. So the
    // answer does not depend on the number of threads.
    const std::size_t places = on_faces_ + on_exact_ + 48;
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
```
*… 101 more lines: [src/brep/face_set_build.cpp:1359-1539](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1359)*
<!-- context:end -->

## Connections
- [[dot-CrossingSearch()]] - `method` [EXTRACTED]
- [[dot-found()]] - `method` [EXTRACTED]
- [[dot-look()]] - `method` [EXTRACTED]
- [[dot-one_side()]] - `method` [EXTRACTED]
- [[dot-walk()]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSet_5]] - `references` [EXTRACTED]
- [[Model_9]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box__1]] - `defines` [EXTRACTED]
- [[exact__1]] - `defines` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[faces__3]] - `defines` [EXTRACTED]
- [[leaves_]] - `defines` [EXTRACTED]
- [[on_exact_]] - `defines` [EXTRACTED]
- [[on_faces_]] - `defines` [EXTRACTED]
- [[size__4]] - `defines` [EXTRACTED]
- [[size_t_40]] - `references` [EXTRACTED]
- [[vector_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306