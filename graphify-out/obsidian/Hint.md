---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 253"
location: "L499"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_253
---

# Hint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Hint` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:499](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:499)

```cpp
// What is known of the metal when the point is in the air. It is at least lo away. With `has` there
// is also a plane at c, the point moved by `to`, and the plane is square to that way: metal that is
// not beyond the plane is at least `other` away. Metal beyond it is seen from c at a right angle or
// more, so it is at least the root of |to|^2 + (d(c) - slack)^2 away.
struct Hint {
  float lo;
  float other;
  V to;
  V main;  // off an edge of a shape: the way to the one of its faces that is farther off
  V line;  // where two planes meet that give lo: the way there, or nothing
  float slack;
  float e;
  bool has;
};
```
<!-- context:end -->

## Connections
- [[V]] - `references` [EXTRACTED]
- [[e_3]] - `defines` [EXTRACTED]
- [[greatest()]] - `references` [EXTRACTED]
- [[grown()_2]] - `references` [EXTRACTED]
- [[has_1]] - `defines` [EXTRACTED]
- [[least()_2]] - `references` [EXTRACTED]
- [[line_5]] - `defines` [EXTRACTED]
- [[lo_10]] - `defines` [EXTRACTED]
- [[main]] - `defines` [EXTRACTED]
- [[other_2]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `references` [EXTRACTED]
- [[slack_3]] - `defines` [EXTRACTED]
- [[to_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_253