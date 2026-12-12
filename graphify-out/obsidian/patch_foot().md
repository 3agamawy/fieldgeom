---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# patch_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:200](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:200)

```cpp
// p is relative to the piece's own origin. A foot farther than `reach` is of no use: it comes back
// as kNotHere.
FG_HD PatchFootF patch_foot(const Patches& all, const Piece& piece, V3 p, float allow,
                            float reach) {
  const V3* c = piece.c;
  // Start at the foot on the tangent plane of the middle.
  const V3 w = p - c[0];
  const float e0 = dot(c[4], c[4]);
  const float f0 = dot(c[4], c[1]);
  const float g0 = dot(c[1], c[1]);
  const float det0 = e0 * g0 - f0 * f0;
  const float x0 = dot(w, c[4]);
  const float y0 = dot(w, c[1]);
  float s = det0 > 0.0F ? in_piece((x0 * g0 - y0 * f0) / det0) : 0.0F;
  float t = det0 > 0.0F ? in_piece((y0 * e0 - x0 * f0) / det0) : 0.0F;
  PatchSpot q = spot_at(piece, s, t);
  V3 d = q.at - p;
  float gu = dot(d, q.u);
  float gv = dot(d, q.v);
  for (int round = 0; round < 12; ++round) {
    const float e = dot(q.u, q.u);
    const float f = dot(q.u, q.v);
    const float g = dot(q.v, q.v);
    float a = e + dot(d, q.uu);
    float m = f + dot(d, q.uv);
    float b = g + dot(d, q.vv);
    if (!(a > 0.0F && b > 0.0F && a * b - m * m > 1e-3F * e * g)) {
      a = e;  // not a bowl here: go down along the tangent plane instead
      m = f;
      b = g;
    }
    // A parameter that stands at a side and wants to leave through it stays there.
    const bool stay_u = (s <= -0.5F && gu >= 0.0F) || (s >= 0.5F && gu <= 0.0F);
    const bool stay_v = (t <= -0.5F && gv >= 0.0F) || (t >= 0.5F && gv <= 0.0F);
    float ds = 0.0F;
    float dt = 0.0F;
    if (!stay_u && !stay_v) {
      const float det = a * b - m * m;
      ds = (m * gv - b * gu) / det;
      dt = (m * gu - a * gv) / det;
      // Where the step leaves the piece, go along its side to the lowest place there.
      const float s1 = in_piece(s + ds);
      const float t1 = in_piece(t + dt);
      if (s1 != s + ds) {
        ds = s1 - s;
        dt = -(gv + m * ds) / b;
      } else if (t1 != t + dt) {
        dt = t1 - t;
        ds = -(gu + m * dt) / a;
      }
    } else if (!stay_u) {
      ds = -gu / a;
    } else if (!stay_v) {
      dt = -gv / b;
    }
    const float s1 = in_piece(s + ds);
    const float t1 = in_piece(t + dt);
    const float moved = size(s1 - s) + size(t1 - t);
    if (!(moved > 1e-7F)) {
      break;
    }
    s = s1;
    t = t1;
    q = spot_at(piece, s, t);
    d = q.at - p;
    gu = dot(d, q.u);
    gv = dot(d, q.v);
    if (moved < 2e-4F) {
      break;  // the next step would be below rounding
    }
  }
  PatchFootF o;
  o.y = -1.0F * d;
  o.far = norm(d);
  const V3 n = cross(q.u, q.v);
  const float len = norm(n);
  o.n = len > 0.0F ? (piece.sense / len) * n : V3{0.0F, 0.0F, 0.0F};
  // The slope that is left. One that only leads out of the piece counts for nothing.
  const bool at_u = (s <= -0.5F && gu >= 0.0F) || (s >= 0.5F && gu <= 0.0F);
  const bool at_v = (t <= -0.5F && gv >= 0.0F) || (t >= 0.5F && gv <= 0.0F);
```
*… 78 more lines: [include/fieldgeom/brep/brick_patch.h:198-355](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:198)*
<!-- context:end -->

## Connections
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Piece_2]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[each_piece()]] - `calls` [EXTRACTED]
- [[in_piece()]] - `calls` [EXTRACTED]
- [[inside_trim()]] - `calls` [EXTRACTED]
- [[larger()]] - `calls` [INFERRED]
- [[least_form()]] - `calls` [EXTRACTED]
- [[root_11]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[spot_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60