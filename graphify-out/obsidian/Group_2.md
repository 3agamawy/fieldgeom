---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L443"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Group

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:443](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:443)

```cpp
// A group of solids in their places, some of them touching, crossing or inside another.
struct Group {
  const char* name;
  struct One {
    const char* file;
    Vec3 at;
    Vec3 turn;  // a rotation vector, in radians
  };
  std::vector<One> solids;
  // Of the points, at most this share may be left to the reference. Without a limit a kernel
  // that answered nothing would pass.
  double most_left = 0.15;
};
```
<!-- context:end -->

## Connections
- [[One]] - `contains` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[groups()]] - `references` [EXTRACTED]
- [[most_left]] - `defines` [EXTRACTED]
- [[name_41]] - `defines` [EXTRACTED]
- [[solids_8]] - `defines` [EXTRACTED]
- [[stand()]] - `references` [EXTRACTED]
- [[vector_127]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48