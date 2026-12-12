---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L252"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:252](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:252)

```cpp
// Follows the curve until it leaves the box, comes back to its start, or reaches a place where
// the surfaces touch.
Walk follow(const Carrier& a, const Carrier& b, const Vec3& start, double sense, double share,
            const Box3& where) {
  const auto across = [&](const Vec3& p) { return cross(normal(a, p), normal(b, p)); };
  Walk w;
  w.points.push_back(start);
  w.ways.push_back(sense * unit(across(start)));
  const double most = 0.05 * std::max(norm(size_of(where)), 1e-3);
  for (int i = 0; i < 40000; ++i) {
    const Vec3 p = w.points.back();
    const Vec3 t = w.ways.back();
    double h = std::min(share * std::min(roundness(a, p), roundness(b, p)), most);
    if (norm(across(p + h * t)) < 0.3) {  // the surfaces are close to touching somewhere near
      for (const double ahead : {0.5, 1.0, 2.0}) {
        Vec3 x = p + (ahead * h) * t;
        if (!touching_point(a, b, x) || norm(x - p) > 2.0 * h || norm(x - p) < 1e-9 ||
            dot(x - p, t) < 0.9 * norm(x - p)) {
          continue;
        }
        const Vec3 c = unit(x - p);
        w.points.push_back(x);
        w.ways.push_back(2.0 * dot(c, t) * c - t);
        return w;
      }
    }
    Vec3 q;
    Vec3 u;
    for (int tries = 0;; ++tries, h *= 0.5) {
      if (tries == 20) throw Refused{"an edge cannot be followed near " + place(p)};
      if (!settle(a, b, p + h * t, t, q) || norm(q - p) > 1.5 * h) continue;
      u = across(q);
      if (norm(u) < 1e-3) {
        throw Refused{"two surfaces touch, or almost touch, where they also cross, near " +
                      place(q)};
      }
      u = sense * unit(u);
      if (dot(u, t) > std::cos(2.0 * share)) break;
    }
    if (i > 2 && dot(start - p, t) > 0.0 && dot(start - q, u) <= 1e-9 * h &&
        norm(start - p) < 1.5 * h && dot(w.ways.front(), t) > 0.0) {
      if (norm(start - p) < 0.3 * norm(q - p)) {  // no tiny last piece
        w.points.pop_back();
        w.ways.pop_back();
      }
      w.points.push_back(start);
      w.ways.push_back(w.ways.front());
      w.closed = true;
      return w;
    }
    w.points.push_back(q);
    w.ways.push_back(u);
    if (!holds(where, q)) return w;
  }
  throw Refused{"an edge does not end near " + place(start)};
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Walk]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[followed()]] - `calls` [EXTRACTED]
- [[holds()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[normal()]] - `calls` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[roundness()]] - `calls` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]
- [[size_of()]] - `calls` [EXTRACTED]
- [[touching_point()]] - `calls` [EXTRACTED]
- [[unit()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20