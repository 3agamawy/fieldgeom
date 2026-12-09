---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L372"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .to_its_side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::to_its_side` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:372](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:372)

```cpp
  // An edge along the place where the surface closes on itself is at both ends of the parameter.
  // It belongs to the end that puts the face on its left.
  void to_its_side(std::vector<Sample>& piece) const {
    for (const int k : {0, 1}) {
      if (!closed_[k]) {
        continue;
      }
      const double width = hi_[k] - lo_[k];
      const double slop = std::max(1e-9 * width, 2.0 * near_ / f_.scale_[k]);
      bool low = true;
      bool high = true;
      for (const Sample& q : piece) {
        low = low && q.at[k] - lo_[k] <= slop;
        high = high && hi_[k] - q.at[k] <= slop;
      }
      const double run = piece.back().at[1 - k] - piece.front().at[1 - k];
      if ((!low && !high) || std::fabs(run) < 1e-9 * (hi_[1 - k] - lo_[1 - k])) {
        continue;
      }
      const double side = (k == 0) == (run > 0.0) ? hi_[k] : lo_[k];
      for (Sample& q : piece) {
        q.at[k] = side;
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_12]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Sample_2]] - `references` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155