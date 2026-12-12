---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L433"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::join` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:433](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:433)

```cpp
  // Joins the end of every chain of sides to the start of another. An end without one must lie at
  // a side of the surface.
  const char* join() {
    std::vector<PatchFace::Side>& sides = f_.sides_;
    std::vector<std::uint32_t> starts;
    for (std::uint32_t i = 0; i < sides.size(); ++i) {
      if (sides[i].before == kNoIndex) {
        starts.push_back(i);
      }
    }
    const double wide[2] = {f_.scale_[0] * (hi_[0] - lo_[0]), f_.scale_[1] * (hi_[1] - lo_[1])};
    const double most = 0.05 * hypot2(wide[0], wide[1]);
    const auto at_end = [&](const double* a) {
      for (const int k : {0, 1}) {
        const double off = std::min(a[k] - lo_[k], hi_[k] - a[k]);
        if (off <= 1e-3 * (hi_[k] - lo_[k]) || f_.scale_[k] * off <= 4.0 * near_) {
          return true;
        }
      }
      return false;
    };
    for (std::uint32_t i = 0; i < sides.size(); ++i) {
      if (sides[i].after != kNoIndex) {
        continue;
      }
      const Vec3 x = point_at(s_, sides[i].b[0], sides[i].b[1]).at;
      double best = most;
      std::size_t with = starts.size();
      for (std::size_t k = 0; k < starts.size(); ++k) {
        const double* a = sides[starts[k]].a;
        const double off = scaled(sides[i].b, a);
        // The same point of space can also be at the other end of a surface that closes on itself.
        // So the surface has to stay at that point all the way from the one end to the other.
        bool same = off < best;
        for (int quarter = 4; quarter > 0 && same; --quarter) {
          const double part = 0.25 * quarter;
          const Vec3 y = point_at(s_, sides[i].b[0] + part * (a[0] - sides[i].b[0]),
                                  sides[i].b[1] + part * (a[1] - sides[i].b[1]))
                             .at;
          same = norm(y - x) <= 2.0 * near_ + 2.0 * kStray;
        }
        if (same) {
          best = off;
          with = k;
        }
      }
      if (with == starts.size()) {
        if (!at_end(sides[i].b)) {
          return "does not close on its surface";
        }
        continue;
      }
      PatchFace::Side& next = sides[starts[with]];
      sides[i].after = starts[with];
      next.before = i;
      sides[i].band += best;
      next.band += best;
      // The two ends are put together, without making a side that has no length.
      const bool whole = next.b[0] != sides[i].b[0] || next.b[1] != sides[i].b[1];
      for (const int k : {0, 1}) {
        (whole ? next.a : sides[i].b)[k] = (whole ? sides[i].b : next.a)[k];
      }
      starts.erase(starts.begin() + static_cast<std::ptrdiff_t>(with));
    }
    for (const std::uint32_t i : starts) {
      if (!at_end(sides[i].a)) {
        return "does not close on its surface";
      }
    }
    return nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_19]] - `calls` [EXTRACTED]
- [[dot-scaled()]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_155