---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# Level

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Level` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:75)

```cpp
// The cells of one level that are to be split, with their lists.
template <class Exec>
struct Level {
  template <class T>
  using Array = typename Exec::template Array<T>;
  explicit Level(Exec& run)
      : place(run),
        upper(run),
        block(run),
        face0(run),
        use0(run),
        face(run),
        vote0(run),
        vote(run),
        use(run) {}

  Array<Place> place;
  Array<float> upper;      // the solid is at most this far from the centre
  Array<u32> block;        // where the entries of its eight children are, in eights
  Array<u32> face0, use0;  // where its lists start, with one more at the end
  Array<u32> face;         // index, with kInBit
  Array<u32> vote0;        // by face of the list: where its votes start, with one more at the end
  Array<u32> vote;
  Array<u32> use;
  u32 cells = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-Level()]] - `method` [EXTRACTED]
- [[Array_11]] - `references` [EXTRACTED]
- [[Place_1]] - `references` [EXTRACTED]
- [[block_2]] - `defines` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_tree()]] - `references` [EXTRACTED]
- [[cells_3]] - `defines` [EXTRACTED]
- [[face_31]] - `defines` [EXTRACTED]
- [[face0_1]] - `defines` [EXTRACTED]
- [[grow()_1]] - `references` [EXTRACTED]
- [[place_10]] - `defines` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[upper_3]] - `defines` [EXTRACTED]
- [[use_4]] - `defines` [EXTRACTED]
- [[use0_1]] - `defines` [EXTRACTED]
- [[vote_2]] - `defines` [EXTRACTED]
- [[vote0_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66