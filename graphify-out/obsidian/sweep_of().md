---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 206"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_206
---

# sweep_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:62)

```cpp
double sweep_of(const Profile& profile, const Side& s) {
  if (s.from == s.to) {
    return 2 * kPi;
  }
  const fg::Frame3 f = arc_frame(profile, s);
  const Vec3 d = profile.corners[s.to] - s.centre;
  const double angle = std::atan2(dot(d, f.y), dot(d, f.x));
  return angle > 0.0 ? angle : angle + 2 * kPi;
}
```
<!-- context:end -->

## Connections
- [[Profile_1]] - `references` [EXTRACTED]
- [[Side_3]] - `references` [EXTRACTED]
- [[arc_frame()]] - `calls` [EXTRACTED]
- [[draw_out()]] - `calls` [EXTRACTED]
- [[in_plane()_1]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_206