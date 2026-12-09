---
source_file: "include/fieldgeom/graph/fingerprint.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# graph/fingerprint.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/graph/fingerprint.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/fingerprint.h) · 37 lines

Recent commits:

- 2026-12-07 · `70e0d8966` · The fingerprint of a design: one formula straight from the graph, and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The fingerprint of a part that was designed here (docs/DECISIONS.md, U30): its field as one
// formula, straight from the graph, and a code made from all its numbers.
//
// The formula is below 0 inside, 0 on the surface and above 0 outside. Its size is the distance to
// the surface or less, as for every min and max of distances. The engine's own distance is better.
//
// Moving or turning the part changes neither. A move is a Transform at the root, and the formula is
// that of what it moves. The code does not mind either when every piece is moved alike. It is the
// code of the design: the same shape made in another way, with a longer drill for a through hole
// say, gets another one. The order of the pieces, their names and the parameters do not matter.
```

> [!abstract]- Full source (37 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The fingerprint of a part that was designed here (docs/DECISIONS.md, U30): its field as one
> // formula, straight from the graph, and a code made from all its numbers.
> //
> // The formula is below 0 inside, 0 on the surface and above 0 outside. Its size is the distance to
> // the surface or less, as for every min and max of distances. The engine's own distance is better.
> //
> // Moving or turning the part changes neither. A move is a Transform at the root, and the formula is
> // that of what it moves. The code does not mind either when every piece is moved alike. It is the
> // code of the design: the same shape made in another way, with a longer drill for a through hole
> // say, gets another one. The order of the pieces, their names and the parameters do not matter.
> #pragma once
>
> #include <string>
>
> #include "fieldgeom/graph/graph.h"
>
> namespace fg::graph {
>
> struct Fingerprint {
>   std::string code;  // "FG1-FIELD-" and 128 bits in hexadecimal. Not complete: "FG1-FIELD-PART-"
>   bool complete = false;  // false: something of the part is not in the formula
>   std::string missing;    // what, when it is not complete
>   // "f(x, y, z) = ..." over several lines, with the names of the pieces after '#'. It has only
>   // + - * / ^ min max abs sqrt and numbers. Empty when there is none.
>   std::string formula;
>   std::string place;  // where a Transform at the root puts the part. Empty: nowhere else
> };
>
> // More pieces than this have no fingerprint. (A piece that is used twice counts twice.)
> inline constexpr std::size_t kMaxFingerprintPieces = 20'000;
>
> // Graph::validate(root) must have found nothing.
> Fingerprint fingerprint(const Graph& graph, NodeId root);
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Fingerprint_1]] - `contains` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[graphfingerprint.cpp]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[view_slices.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225