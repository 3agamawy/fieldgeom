---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L571"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:571](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:571)

```cpp
struct Writer {
  PartsT<double> parts;
  P<double> c;  // the centre of the cell
  double H;     // from there to its corners
  double D;     // nothing in the list is farther from a point of the cell
  double eps;
  Sink out;
  std::uint32_t count;
  std::uint32_t cost;
  double error;

  FG_HD void begin() {
    out.size = 0;
    count = cost = 0;
    error = distance_error(H, D, 0.0);
  }
  FG_HD void worse(double e) { error = most(error, e); }

  // a z R c: an axis as radial() reads it. X: how far from `from` points are asked about.
  FG_HD std::uint32_t axis(const P<double>& o, const P<double>& z, double r, const P<double>& from,
                           double X, bool with_z, double& radii) {
    P<double> flat = from - o;
    if (with_z) {
      flat = flat - times(dot(flat, z), z);
    }
    const double rho = norm(flat);
    out.put(flat);
    if (with_z) {
      out.put(z);
    }
    out.put(r);
    out.put(rho - r);
    if (rho < 4.0 * X) {
      radii = most(radii, r);
      return kDirect;
    }
    return 0U;
  }

  // One curve relative to `from`, for points within X of it. False: none of them has its nearest
  // point there, and nothing is written.
  FG_HD bool curve(const UseT<double>& u, const P<double>& n, const P<double>& from, double X,
                   bool vote, double& radii) {
    const CurveT<double>& k = parts.curves[u.curve];
    const int part = span(k, from, X);
    if (part == kNone || (k.kind == kPoint && beaten(parts, u, from, X))) {
      return false;
    }
    const std::uint32_t at = out.size;
    out.put_word(0);
    if (!vote) {
      out.put_word(u.name);
      ++count;
    }
    std::uint32_t flags = k.flags;
    if (k.kind == kLine) {
      const double t = dot(from - k.o, k.z);
      out.put(k.o + times(t, k.z) - from);
      out.put(k.z);
      out.put(-t);
      out.put(k.len - t);
      out.put(n);
    } else if (k.kind == kCircle) {
      if (part == kWhole) {
        flags &= ~static_cast<std::uint32_t>(kArcMask);
      }
      flags |= axis(k.o, k.z, k.radius, from, X, true, radii);
      out.put(dot(from - k.o, k.z));
      out.put(n.x);
      out.put(n.y);
      if ((flags & kArcMask) != 0U) {
        out.put(k.n0);
        out.put(k.v0 - from);
        out.put(k.n1);
        out.put(k.v1 - from);
      }
    } else if (k.kind == kPoint) {
      out.put(k.o - from);
      out.put(n);
    } else {
```
*… 87 more lines: [include/fieldgeom/brep/brick_parts.h:571-737](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:571)*
<!-- context:end -->

## Connections
- [[P]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[axis_1]] - `calls` [INFERRED]
- [[beaten()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[entry()]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[span()]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11