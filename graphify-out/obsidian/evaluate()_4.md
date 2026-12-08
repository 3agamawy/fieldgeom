---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L403"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:403](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:403)

```cpp
template <class Ask = NoVote>
FG_HD Answer evaluate(const Cell& cell, const float* words, V3 p, float allow, float slack,
                      const Ask& ask = {}) {
  Answer o;
  if (cell.side == kAllRedo) {
    o.face = kNoList;
    return o;
  }
  const float error = cell.error;
  float plus = kFar;   // the nearest feature that says outside
  float minus = kFar;  // and the nearest that says inside
  float best = kFar;
  float unsure = kFar;  // the nearest face whose trim float32 cannot decide
  float boxed = kFar;   // the nearest box with something in it that float32 cannot answer
  float dark = kFar;    // the nearest face that is not evaluated
  float open = kFar;    // the nearest of those three kinds, and the way off it
  V3 off_open{0.0F, 0.0F, 0.0F};
  std::uint32_t nearest = 0;
  float extra = 0.0F;
  V3 g{0.0F, 0.0F, 1.0F};
  V3 normal{0.0F, 0.0F, 1.0F};
  const float* v = words + cell.first;
  for (std::uint32_t i = 0; i < cell.count; ++i) {
    const std::uint32_t head = word(v);
    const std::uint32_t kind = head & 15U;
    const std::uint32_t face = word(v + 1);
    float dist;
    float w;
    float sure;  // how large w must be to be believed
    V3 y;
    V3 up;
    if (kind <= kTorus) {
      const std::uint32_t voting = word(v + 2);
      const float* numbers = v + 3;
      const float* votes = numbers + size_of_face(kind);
      v = votes + voting;
      const FootF f = foot_of(head, numbers, p);
      dist = size(f.off);
      if (!f.valid || dist > best + 8.0F * error + allow) {
        continue;
      }
      if (voting != 0U) {
        int told = vote(head, votes, p, f, allow);
        told = told == kUnsure ? ask(face) : told;
        if (told == kOut) {
          continue;
        }
        if (told == kUnsure) {
          unsure = smaller(unsure, dist);
          if (dist < open) {
            open = dist;
            off_open = f.off * f.n;
          }
          continue;
        }
        extra = told == kBeside ? allow : extra;
      }
      w = f.s;
      sure = error;
      y = f.off * f.n;
      up = f.sense * f.n;
    } else {
      const Near n = nearby(head, v + 2, p);
      v += 2 + size_of(head);
      if (kind == kRedo || kind == kDark) {
        float& least = kind == kRedo ? boxed : dark;
        least = smaller(least, n.dist);
        if (n.dist < open) {
          open = n.dist;
          off_open = n.y;
        }
        continue;
      }
      dist = n.dist;
      w = n.w;
      sure = error + 0.001F * dist;
      y = n.y;
      up = n.y;
    }
    if (!(w < -sure)) {
```
*… 79 more lines: [include/fieldgeom/brep/brick_kernel.h:402-560](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:402)*
<!-- context:end -->

## Connections
- [[dot-word()_1]] - `calls` [INFERRED]
- [[Cell]] - `references` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[along()_2]] - `calls` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[larger()]] - `calls` [EXTRACTED]
- [[lookup()_1]] - `calls` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [EXTRACTED]
- [[second_look()]] - `calls` [INFERRED]
- [[side_of()_1]] - `calls` [EXTRACTED]
- [[sides()_1]] - `calls` [INFERRED]
- [[size()]] - `calls` [EXTRACTED]
- [[size_of()_1]] - `calls` [EXTRACTED]
- [[size_of_face()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [EXTRACTED]
- [[vote()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86