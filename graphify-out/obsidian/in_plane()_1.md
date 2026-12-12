---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 206"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_206
---

# in_plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:73)

```cpp
// The distance from (x, y) to the profile, negative inside.
double in_plane(const Profile& profile, double x, double y) {
  const Vec3 p{x, y, 0.0};
  double best = std::numeric_limits<double>::infinity();
  for (const Side& s : profile.sides) {
    const Vec3 a = profile.corners[s.from];
    const Vec3 b = profile.corners[s.to];
    best = std::min({best, norm(p - a), norm(p - b)});
    if (s.radius == 0.0) {
      const double t = dot(p - a, b - a) / dot(b - a, b - a);
      if (t > 0.0 && t < 1.0) {
        best = std::min(best, norm(p - a - t * (b - a)));
      }
      continue;
    }
    const fg::Frame3 f = arc_frame(profile, s);
    double angle = std::atan2(dot(p - s.centre, f.y), dot(p - s.centre, f.x));
    angle += angle < 0.0 ? 2 * kPi : 0.0;
    if (angle <= sweep_of(profile, s)) {
      best = std::min(best, std::fabs(norm(p - s.centre) - s.radius));
    }
  }
  return profile.inside(x, y) ? -best : best;
}
```
<!-- context:end -->

## Connections
- [[Profile_1]] - `references` [EXTRACTED]
- [[arc_frame()]] - `calls` [EXTRACTED]
- [[drawn_out()]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[sweep_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_206