---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 196"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# arc_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:57)

```cpp
fg::Frame3 arc_frame(const Profile& profile, const Side& s) {
  const Vec3 z{0.0, 0.0, s.left ? 1.0 : -1.0};
  const Vec3 x = along(profile.corners[s.from] - s.centre);
  return {s.centre, x, cross(z, x), z};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Profile]] - `references` [EXTRACTED]
- [[Side_2]] - `references` [EXTRACTED]
- [[along()_1]] - `calls` [EXTRACTED]
- [[draw_out()]] - `calls` [EXTRACTED]
- [[in_plane()_1]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[sweep_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196