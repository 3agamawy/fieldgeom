---
source_file: "include/fieldgeom/brep/brick_fine.h"
type: "code"
community: "Community 11"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::FineVote::operator()` · in [[brick_fine.h]] · [include/fieldgeom/brep/brick_fine.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_fine.h:35)

```cpp
  FG_HD int operator()(std::uint32_t name) const {
    constexpr std::uint32_t kMost = 2048;  // a long list would keep the card busy for too long
    const std::uint32_t index = name < fine->names ? fine->face_at[name] : kNoFace;
    if (index == kNoFace) {
      return kUnsure;
    }
    const FaceT<double>& f = fine->parts.faces[index];
    const FootT<double> at = foot(f, p - fine->mid);
    if (!at.ok || f.count == 0U || f.count > kMost) {
      return kUnsure;
    }
    const double error = fine->error * (1.0 + at.stretch);
    double in = kHuge;   // no piece that may say inside is nearer than this
    double out = kHuge;  // and none that may say outside
    double upper = kHuge;
    for (std::uint32_t i = 0; i < f.count; ++i) {
      const UseT<double>& u = fine->parts.uses[f.first + i];
      const CurveT<double>& k = fine->parts.curves[u.curve];
      const NearT<double> n = near_to(k, u.n, at.q);
      if (!n.on) {
        continue;
      }
      const double off = error + 6.0 * k.off;
      if (!(n.w < -off)) {
        in = least(in, n.dist - off);
      }
      if (!(n.w > off)) {
        out = least(out, n.dist - off);
      }
      if (k.kind != kRedo) {  // that one is a box, and the edge is somewhere in it
        upper = least(upper, n.dist + off);
      }
    }
    return upper < out ? kIn : (upper < in ? kOut : kUnsure);
  }
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[FineVote]] - `method` [EXTRACTED]
- [[foot()_1]] - `calls` [INFERRED]
- [[least()]] - `calls` [INFERRED]
- [[near_to()]] - `calls` [INFERRED]
- [[uint32_t_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11