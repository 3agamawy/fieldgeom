---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L201"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::follow` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:201](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:201)

```cpp
  // Follows an edge from its middle to both ends. The middle is the place that is least likely to
  // lie where the surface closes on itself or runs together in a point.
  const char* follow(const BoundaryRun& r) {
    // Unless the middle is such a point: then it starts beside it.
    Sample middle;
    Vec3 x;
    for (const double t : {0.5, 0.39, 0.64}) {
      middle.t = t;
      if (!r.at(t, x)) {
        return "has an edge that cannot be followed";
      }
      bool clear = true;
      for (int end = 0; end < 4; ++end) {
        const int k = end / 2;
        const double side = end % 2 == 0 ? lo_[k] : hi_[k];
        clear = clear && (!point_[k][end % 2] || norm(at_side(k, side, 0.5) - x) > 100.0 * near_);
      }
      if (clear) {
        break;
      }
    }
    const PatchFoot foot = f_.nearest_untrimmed(x);
    middle.at[0] = foot.u;
    middle.at[1] = foot.v;
    if (!(settle(x, middle) <= near_)) {
      return "has an edge that does not lie on its surface";
    }
    std::vector<std::vector<Sample>> back;
    if (const char* why = walk(r, middle, 0.0, back)) {
      return why;
    }
    std::vector<std::vector<Sample>> ahead;
    if (const char* why = walk(r, middle, 1.0, ahead)) {
      return why;
    }
    for (std::size_t i = back.size(); i-- > 0;) {
      pieces_.emplace_back(back[i].rbegin(), back[i].rend());
    }
    pieces_.back().back().off = ahead[0].front().off;
    pieces_.back().insert(pieces_.back().end(), ahead[0].begin() + 1, ahead[0].end());
    for (std::size_t i = 1; i < ahead.size(); ++i) {
      pieces_.push_back(std::move(ahead[i]));
    }
    return nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-at_side()]] - `calls` [EXTRACTED]
- [[dot-run()_19]] - `calls` [EXTRACTED]
- [[dot-settle()_2]] - `calls` [EXTRACTED]
- [[dot-walk()_2]] - `calls` [EXTRACTED]
- [[BoundaryRun]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_155