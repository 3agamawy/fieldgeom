---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 413"
location: "L391"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_413
---

# judge_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:391](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:391)

```cpp
EndCounts judge_ends(const view::WitnessCache& cache, const Vec3& half, double hole_x,
                     double hole_radius) {
  EndCounts out;
  const double sides[3] = {half.x, half.y, half.z};
  for (const view::Witness& w : cache.points) {
    ++out.witnesses;
    const double p[3] = {w.point.x, w.point.y, w.point.z};
    const double n[3] = {w.normal.x, w.normal.y, w.normal.z};
    // The face: the axis its normal runs along, or the wall of the hole.
    int face = -1;
    for (int a = 0; a < 3; ++a) {
      if (std::abs(n[a]) > 0.99) face = a;
    }
    const bool flat_with_hole = face == 2 && hole_radius > 0.0;
    const double from_axis = std::hypot(p[0] - hole_x, p[1]);
    // How far the nearest edge of the face is, in the plane of the disc.
    double nearest = 1e300;
    for (int a = 0; a < 3; ++a) {
      if (a == face || (face < 0 && a != 2)) continue;
      nearest = std::min({nearest, sides[a] - p[a], sides[a] + p[a]});
    }
    if (flat_with_hole) nearest = std::min(nearest, std::abs(from_axis - hole_radius));
    out.with_ends += w.ended > 0;
    if (nearest > w.footprint + 1e-9 && w.ended > 0) ++out.on_far;
    if (nearest < 0.9 * w.footprint && w.ended == 0) ++out.missing;
    for (std::uint8_t k = 0; k < w.ended; ++k) {
      ++out.ends;
      const view::End& e = w.ends[k];
      const double along[3] = {e.along.x, e.along.y, e.along.z};
      bool fits = false;
      for (int a = 0; a < 3 && !fits; ++a) {
        if (a == face || (face < 0 && a != 2) || std::abs(along[a]) < 1.0 - 1e-6) continue;
        const double edge = along[a] > 0.0 ? sides[a] - p[a] : sides[a] + p[a];
        if (std::abs(e.at - edge) <= cache.tolerance) {
          fits = true;
          out.worst_straight = std::max(out.worst_straight, std::abs(e.at - edge));
        }
      }
      if (!fits && flat_with_hole) {
        // The line touches the hole, and the hole lies beyond it.
        const double to_axis = (hole_x - p[0]) * along[0] + (0.0 - p[1]) * along[1] - e.at;
        const double off = std::abs(to_axis - hole_radius);
        if (off <= w.footprint * w.footprint / (2.0 * hole_radius) + cache.tolerance) {
          fits = true;
          out.worst_round = std::max(out.worst_round, off);
        }
      }
      if (!fits) ++out.outside;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[EndCounts]] - `references` [EXTRACTED]
- [[TEST()_35]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_413