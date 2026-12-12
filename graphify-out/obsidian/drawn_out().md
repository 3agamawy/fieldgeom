---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 206"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_206
---

# drawn_out()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:98](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:98)

```cpp
// The distance to the profile drawn out from z0 to z1, negative inside.
double drawn_out(const Profile& profile, double z0, double z1, Vec3 p) {
  const double flat = in_plane(profile, p.x, p.y);
  const double up = std::max(z0 - p.z, p.z - z1);
  return flat <= 0.0 && up <= 0.0 ? std::max(flat, up)
                                  : std::hypot(std::max(flat, 0.0), std::max(up, 0.0));
}
```
<!-- context:end -->

## Connections
- [[Profile_1]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[in_plane()_1]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_206