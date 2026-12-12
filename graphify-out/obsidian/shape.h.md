---
source_file: "include/fieldgeom/graph/shape.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# shape.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/graph/shape.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/shape.h) · 82 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature
- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A shape file: one field graph and the node that is the shape, as JSON in one fixed form. The
// same shape always gives the same bytes, so two files can be compared as text. This is the
// graph's own format (docs/ARCHITECTURE.md, "Serialization"): there is no second one.
//
//   {
//     "schema_version": 1,                   the version of this layout
//     "units": "mm",
//     "root": 4,                             the id of the node that is the shape
//     "params": [
//       {"id": 1, "name": "hole", "value": 10}
//     ],
//     "nodes": [                             by increasing id; kinds and numbers as in graph.h
//       {"id": 1, "kind": "box", "name": "block", "args": [40, 30, 12]},
//       {"id": 2, "kind": "cylinder", "args": [{"param": 1}, 20]},
//       {"id": 3, "kind": "transform", "inputs": [2], "args": [20, 15, 6]},
//       {"id": 4, "kind": "difference", "inputs": [1, 3]}
//     ]
//   }
//
// A node may also have "resources" (imported solids, each the 64 hexadecimal digits of its
// content id) and "suppressed": true. "next_ids": [node, parameter] is written only when an id
// was given out and is no longer in the graph, so that it is never given out again.
//
// The features and datums of the shape (fieldgeom/graph/feature.h) follow the nodes, when there
// are any, each by increasing id:
//
//     "datums": [
//       {"id": 1, "kind": "axis", "name": "hole axis", "args": [20, 15, 0, 0, 0, 1]}
```

> [!abstract]- Full source (82 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A shape file: one field graph and the node that is the shape, as JSON in one fixed form. The
> // same shape always gives the same bytes, so two files can be compared as text. This is the
> // graph's own format (docs/ARCHITECTURE.md, "Serialization"): there is no second one.
> //
> //   {
> //     "schema_version": 1,                   the version of this layout
> //     "units": "mm",
> //     "root": 4,                             the id of the node that is the shape
> //     "params": [
> //       {"id": 1, "name": "hole", "value": 10}
> //     ],
> //     "nodes": [                             by increasing id; kinds and numbers as in graph.h
> //       {"id": 1, "kind": "box", "name": "block", "args": [40, 30, 12]},
> //       {"id": 2, "kind": "cylinder", "args": [{"param": 1}, 20]},
> //       {"id": 3, "kind": "transform", "inputs": [2], "args": [20, 15, 6]},
> //       {"id": 4, "kind": "difference", "inputs": [1, 3]}
> //     ]
> //   }
> //
> // A node may also have "resources" (imported solids, each the 64 hexadecimal digits of its
> // content id) and "suppressed": true. "next_ids": [node, parameter] is written only when an id
> // was given out and is no longer in the graph, so that it is never given out again.
> //
> // The features and datums of the shape (fieldgeom/graph/feature.h) follow the nodes, when there
> // are any, each by increasing id:
> //
> //     "datums": [
> //       {"id": 1, "kind": "axis", "name": "hole axis", "args": [20, 15, 0, 0, 0, 1]}
> //     ],
> //     "features": [
> //       {"id": 1, "kind": "hole", "name": "H1", "makers": [2],
> //        "faces": [{"role": "wall", "node": 2, "face": 0}],        "number" when it is not 1
> //        "inputs": [{"feature": 2, "role": "top"}],
> //        "relations": [{"kind": "depends_on", "to": 2}], "note": "...", "suppressed": true}
> //     ]
> //
> // "next_ids" then has four numbers when a feature or datum id was given out and is gone: node,
> // parameter, feature, datum. A maker or a face whose node is no longer in the graph is read as it
> // is: that is the feature's state (missing), not damage.
> //
> // Writing leaves out what is empty. Reading accepts the members of an object in any order, and
> // refuses everything it does not know: a file is never half understood.
> //
> // Version 1 is frozen (docs/specs/SHAPE_FORMAT.md, docs/specs/shape_v1.schema.json). The first
> // member was called "fieldgeom_shape" before the freeze: that spelling is still read, and never
> // written. "profiles" and "revolves", and the kinds profile2d, revolve and sweep, are names that
> // version 1 holds back: a file that uses one is refused.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <string_view>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/graph.h"
>
> namespace fg::graph {
>
> inline constexpr std::uint32_t kShapeVersion = 1;
>
> struct Shape {
>   Graph graph;
>   NodeId root;
>   Features features;  // what the pieces of the graph are (fieldgeom/graph/feature.h)
>   friend bool operator==(const Shape&, const Shape&) = default;
> };
>
> // The shape in its one form. A number that is not finite is written as null, which no reader
> // accepts: a graph that holds one is not a shape.
> std::string to_json(const Shape& shape);
>
> // Reads a shape. False: `out` is untouched, and `found` says what is wrong and on which line
> // (codes "shape.*", and "graph.*" for a graph that reads but cannot be built).
> bool from_json(std::string_view text, Shape& out, Diagnostics& found);
>
> // Is this the text of a JSON object, as a shape file is? (A STEP file never is.)
> bool looks_like_shape(std::string_view text);
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Shape]] - `contains` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[design_speed.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[featurecheck.h]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[fgmodel.cpp]] - `imports` [EXTRACTED]
- [[field_apart_test.cpp]] - `imports` [EXTRACTED]
- [[formula_gaps.cpp]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[oracle_test.cpp]] - `imports` [EXTRACTED]
- [[patch_id_test.cpp]] - `imports` [EXTRACTED]
- [[scene.cpp]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[shape.cpp]] - `imports` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[shape_test.cpp]] - `imports` [EXTRACTED]
- [[shape_v1_test.cpp]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344