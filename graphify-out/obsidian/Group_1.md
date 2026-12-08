---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Group

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:315](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:315)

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
};
```
<!-- context:end -->

## Connections
- [[One]] - `contains` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[groups()]] - `references` [EXTRACTED]
- [[name_29]] - `defines` [EXTRACTED]
- [[solids_6]] - `defines` [EXTRACTED]
- [[stand()]] - `references` [EXTRACTED]
- [[vector_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48