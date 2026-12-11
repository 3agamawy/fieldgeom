---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 153"
location: "L1373"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .found()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1373](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1373)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-add()_14]] - `calls` [INFERRED]
- [[dot-answer()]] - `calls` [INFERRED]
- [[dot-look()]] - `calls` [EXTRACTED]
- [[dot-run()_14]] - `calls` [INFERRED]
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[corner_middle()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153