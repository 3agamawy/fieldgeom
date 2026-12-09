---
source_file: "include/fieldgeom/brep/brick_fine.h"
type: "code"
community: "Community 182"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_182
---

# FineVote

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::FineVote` · in [[brick_fine.h]] · [include/fieldgeom/brep/brick_fine.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_fine.h:31)

```cpp
// Asks every piece of the face's boundary, with the rule of vote() in brick_kernel.h.
struct FineVote {
  const Fine* fine;
  P<double> p;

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
};
```
<!-- context:end -->

## Connections
- [[dot-operator()()_6]] - `method` [EXTRACTED]
- [[Fine]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[brick_fine.h]] - `contains` [EXTRACTED]
- [[fine_3]] - `defines` [EXTRACTED]
- [[p_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_182