---
source_file: "include/fieldgeom/brep/brick_fine.h"
type: "code"
community: "Community 223"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# brick_fine.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_fine.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_fine.h) · 87 lines

Recent commits:

- 2026-12-10 · `83dcecce9` · bricks: solids without freeform faces do not pay for them on the GPU
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A second opinion in float64, for the few points where the kernel cannot tell in float32 whether
// the foot of a point is inside a face. That happens where two pieces of the boundary run closer
// together than float32 can see, as at the end of a thin sliver: then they are equally near and
// say different things. Here the whole boundary of the face is asked. Compiled for the processor
// and for the graphics card, with the same bits on both, like brick_kernel.h.
//
// The card does this in a second run over what the first one left open. In the same run it would
// make all the others a fifth slower (measured), although hardly any of them needs it.
```

> [!abstract]- Full source (87 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A second opinion in float64, for the few points where the kernel cannot tell in float32 whether
> // the foot of a point is inside a face. That happens where two pieces of the boundary run closer
> // together than float32 can see, as at the end of a thin sliver: then they are equally near and
> // say different things. Here the whole boundary of the face is asked. Compiled for the processor
> // and for the graphics card, with the same bits on both, like brick_kernel.h.
> //
> // The card does this in a second run over what the first one left open. In the same run it would
> // make all the others a fifth slower (measured), although hardly any of them needs it.
> #pragma once
>
> #include <cstdint>
>
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/brep/brick_parts.h"
>
> namespace fg::brep::brick {
>
> inline constexpr std::uint32_t kNoFace = 0xFFFFFFFFU;
>
> struct Fine {
>   PartsT<double> parts;
>   const std::uint32_t* face_at;  // by a face's name: which of parts.faces it is, or kNoFace
>   std::uint32_t names;
>   P<double> mid;  // everything in `parts` is relative to this
>   double error;   // how far a piece may be off: rounding and the gaps of the file
> };
>
> // Asks every piece of the face's boundary, with the rule of vote() in brick_kernel.h.
> struct FineVote {
>   const Fine* fine;
>   P<double> p;
>
>   FG_HD int operator()(std::uint32_t name) const {
>     constexpr std::uint32_t kMost = 2048;  // a long list would keep the card busy for too long
>     const std::uint32_t index = name < fine->names ? fine->face_at[name] : kNoFace;
>     if (index == kNoFace) {
>       return kUnsure;
>     }
>     const FaceT<double>& f = fine->parts.faces[index];
>     const FootT<double> at = foot(f, p - fine->mid);
>     if (!at.ok || f.count == 0U || f.count > kMost) {
>       return kUnsure;
>     }
>     const double error = fine->error * (1.0 + at.stretch);
>     double in = kHuge;   // no piece that may say inside is nearer than this
>     double out = kHuge;  // and none that may say outside
>     double upper = kHuge;
>     for (std::uint32_t i = 0; i < f.count; ++i) {
>       const UseT<double>& u = fine->parts.uses[f.first + i];
>       const CurveT<double>& k = fine->parts.curves[u.curve];
>       const NearT<double> n = near_to(k, u.n, at.q);
>       if (!n.on) {
>         continue;
>       }
>       const double off = error + 6.0 * k.off;
>       if (!(n.w < -off)) {
>         in = least(in, n.dist - off);
>       }
>       if (!(n.w > off)) {
>         out = least(out, n.dist - off);
>       }
>       if (k.kind != kRedo) {  // that one is a box, and the edge is somewhere in it
>         upper = least(upper, n.dist + off);
>       }
>     }
>     return upper < out ? kIn : (upper < in ? kOut : kUnsure);
>   }
> };
>
> template <bool kPatches = true>
> FG_HD Answer second_look(const View& view, double px, double py, double pz) {
>   const std::uint32_t at = cell_at(view, px, py, pz);
>   const Cell& cell = view.cells[at];
>   const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
>              static_cast<float>(pz - cell.z)};
>   const Answer o = evaluate<kPatches>(view, cell, p, FineVote{view.fine, P<double>{px, py, pz}});
>   return o.state == kSideOpen ? settle_side<kPatches>(view, px, py, pz, o) : o;
> }
>
> // Is it one of those points?
> FG_HD bool may_look_again(const View& view, const Answer& a) {
>   return a.state == kAskReference && a.face == kTrimUnsure && view.fine != nullptr;
> }
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[Fine]] - `contains` [EXTRACTED]
- [[FineVote]] - `contains` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[brick_parts.h]] - `imports` [EXTRACTED]
- [[brick_scene.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[may_look_again()]] - `contains` [EXTRACTED]
- [[second_look()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223