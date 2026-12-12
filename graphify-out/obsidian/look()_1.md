---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 277"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:167](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:167)

```text
__device__ void look(const View& v, const Piece& piece, const double3& at, State& state,
                     float& open_at) {
  const float3 p = make_float3(float(at.x - piece.centre[0]), float(at.y - piece.centre[1]),
                               float(at.z - piece.centre[2]));
  float3 c[4][4];
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      c[i][j] = make_float3(piece.c[i][j][0], piece.c[i][j][1], piece.c[i][j][2]);
    }
  }
  // Start at the foot on the tangent plane of the middle.
  const float3 w = p - c[0][0];
  const float e0 = dot(c[1][0], c[1][0]);
  const float f0 = dot(c[1][0], c[0][1]);
  const float g0 = dot(c[0][1], c[0][1]);
  const float det0 = e0 * g0 - f0 * f0;
  const float x0 = dot(w, c[1][0]);
  const float y0 = dot(w, c[0][1]);
  const auto clamp = [](float x) { return fminf(fmaxf(x, -0.5F), 0.5F); };
  float s = det0 > 0.0F ? clamp((x0 * g0 - y0 * f0) / det0) : 0.0F;
  float t = det0 > 0.0F ? clamp((y0 * e0 - x0 * f0) / det0) : 0.0F;
  Spot q = evaluate(c, s, t);
  float3 d = q.at - p;
  float gu = dot(d, q.u);
  float gv = dot(d, q.v);
  for (int round = 0; round < 12; ++round) {
    const float e = dot(q.u, q.u);
    const float f = dot(q.u, q.v);
    const float g = dot(q.v, q.v);
    const bool stay_u = (s <= -0.5F && gu >= 0.0F) || (s >= 0.5F && gu <= 0.0F);
    const bool stay_v = (t <= -0.5F && gv >= 0.0F) || (t >= 0.5F && gv <= 0.0F);
    float a = e + dot(d, q.uu);
    float m = f + dot(d, q.uv);
    float b = g + dot(d, q.vv);
    if (!(a > 0.0F && b > 0.0F && a * b - m * m > 1e-3F * e * g)) {
      a = e;
      m = f;
      b = g;
    }
    float ds = 0.0F;
    float dt = 0.0F;
    if (!stay_u && !stay_v) {
      const float det = a * b - m * m;
      ds = (m * gv - b * gu) / det;
      dt = (m * gu - a * gv) / det;
      // Where the step leaves the piece, go along its side to the lowest place there.
      const float s1 = clamp(s + ds);
      const float t1 = clamp(t + dt);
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
    const float s1 = clamp(s + ds);
    const float t1 = clamp(t + dt);
    const float moved = fabsf(s1 - s) + fabsf(t1 - t);
    if (!(moved > 1e-7F)) {
      break;
    }
    s = s1;
    t = t1;
    q = evaluate(c, s, t);
    d = q.at - p;
    gu = dot(d, q.u);
    gv = dot(d, q.v);
    if (moved < 2e-4F) {
      break;  // the next step would be below rounding
    }
  }
  const float r = sqrtf(dot(d, d));
  const float err = piece.err + 4.0F * kEps * (fabsf(p.x) + fabsf(p.y) + fabsf(p.z));
  // What the slope that is left can still mean, up to the sides of the piece.
  const float drop = fminf(fminf((-0.5F - s) * gu, (0.5F - s) * gu), 0.0F) +
```
*… 53 more lines: [bench/freeform_trial.cu:167-299](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:167)*
<!-- context:end -->

## Connections
- [[Piece_11]] - `references` [EXTRACTED]
- [[State]] - `references` [EXTRACTED]
- [[View_2]] - `references` [EXTRACTED]
- [[answer()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [EXTRACTED]
- [[dot()_4]] - `calls` [EXTRACTED]
- [[double3]] - `references` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[inside()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277