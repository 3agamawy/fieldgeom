---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L670"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:670](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:670)

```cpp
  // `votes`: the pieces of its boundary that can be nearest to a foot point of the cell. `limit`:
  // none of them is farther from the foot of the centre. None: every foot is inside the face.
  FG_HD bool face(std::uint32_t index, const std::uint32_t* votes, std::uint32_t voting,
                  double limit) {
    const FaceT<double>& f = parts.faces[index];
    const std::uint32_t at = out.size;
    out.put_word(0);
    out.put_word(f.name);
    out.put_word(0);
    ++count;
    double radii = 0.0;
    std::uint32_t flags = 0;
    if (f.kind == kPlane) {
      out.put(times(f.sense, f.z));
      out.put(f.sense * dot(c - f.o, f.z));
    } else if (f.kind == kCone) {
      const Axial<double> l = axial(f.o, f.z, c);
      flags = axis(f.o, f.z, l.rho, c, H, true, radii);
      out.put(f.sense);
      out.put((l.rho - f.r) * f.c1 - l.up * f.s1);
      out.put(l.rho * f.s1 + l.up * f.c1 + f.tip);
      out.put(f.c1);
      out.put(f.s1);
    } else {
      flags = axis(f.o, f.z, f.kind == kTorus ? f.big : f.r, c, H, f.kind != kSphere, radii);
      out.put(f.sense);
      if (f.kind == kTorus) {
        out.put(dot(c - f.o, f.z));
        out.put(f.r);
        radii += f.r;
      }
    }
    worse(distance_error(H, D, radii));
    cost += f.kind == kPlane ? 1 : 2;
    std::uint32_t written = 0;
    if (voting != 0U) {
      const std::uint32_t from = out.size;
      const P<double> q = foot(f, c).q;
      bool round = false;
      const double X = spread(f, c, H, round) + eps;
      const double wide = kUnit * (40.0 * H + 8.0 * norm(c - f.o));
      out.put(0.0);
      out.put(f.kind == kPlane ? 0.0 : 4.0 * wide);
      out.put(q - c);
      double vote_radii = 0.0;
      double stray = 0.0;
      for (std::uint32_t i = 0; i < voting; ++i) {
        const UseT<double>& u = parts.uses[votes[i]];
        if (curve(u, u.n, q, X, true, vote_radii)) {
          ++written;
          stray = most(stray, parts.curves[u.curve].off);
        }
      }
      if (written > 1000U) {
        return false;
      }
      const double foot_error = kUnit * (70.0 * H + 40.0 * (D + radii));
      const double vote_error = kUnit * (70.0 * X + 30.0 * (limit + X + vote_radii));
      const std::uint32_t end = out.size;
      out.size = from;
      out.put(2.0 * (foot_error + vote_error) + 6.0 * stray + 2.0 * kSame);
      out.size = end;
      out.set(at + 2, end - from);
      worse(distance_error(H, D, radii) + stray);
      cost += (written + 1) / 2;
    }
    out.set(at, f.kind | flags << 4 | written << 16);
    return true;
  }
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[axis_1]] - `calls` [INFERRED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[curve()]] - `calls` [EXTRACTED]
- [[distance_error()]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[most()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]
- [[uint32_t_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11