---
source_file: "include/fieldgeom/core/own_frame.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# own_frame.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/own_frame.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/own_frame.h) · 51 lines

Recent commits:

- 2026-12-07 · `70e0d8966` · The fingerprint of a design: one formula straight from the graph, and a code

Opening comment:

```cpp
// Units: millimetres.
//
// The frame a part itself gives, whatever way it was moved or turned. Both fingerprints use it: of
// a solid with faces (fieldgeom/brep/fingerprint.h) and of a design
// (fieldgeom/graph/fingerprint.h).
```

> [!abstract]- Full source (51 lines)
> ```cpp
> // Units: millimetres.
> //
> // The frame a part itself gives, whatever way it was moved or turned. Both fingerprints use it: of
> // a solid with faces (fieldgeom/brep/fingerprint.h) and of a design
> // (fieldgeom/graph/fingerprint.h).
> #pragma once
>
> #include <cstdint>
> #include <functional>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/vec.h"
>
> namespace fg {
>
> // The numbers of a fingerprint are compared on a grid of this step, in mm. When two features move
> // by 0.001 mm against each other, one of them moves by at least 0.0005 mm, and by at least 0.00028
> // mm along one axis. It is no round number, so that the sizes people choose do not lie between two
> // steps.
> inline constexpr double kFingerprintStep = 0.00020123;
>
> // A vector that moves with the part.
> struct Pointer {
>   int tag = 0;  // what it comes from
>   Vec3 v;
> };
>
> struct OwnVectors {
>   Vec3 origin;
>   double reach = 1.0;             // how far the part goes from there, about
>   std::vector<Pointer> pointers;  // from what belongs to the shape
>   std::vector<Vec3> spare;        // from how the file describes it: unit vectors
> };
>
> // The origin is the mean of the points. `radius`: the part goes at least this far from one of them.
> // The pointers that are there are directions: they get the length `reach`. The points come after.
> void set_origin(OwnVectors& own, std::span<const Vec3> points, double radius);
>
> // `seen` gives a hash of the numbers that the part has in a frame. A symmetric part gives several
> // frames that see the same numbers, and any of those will do. Only right-handed frames are tried,
> // so a mirrored part is another part.
> Frame3 own_frame(const OwnVectors& own, const std::function<std::uint64_t(const Frame3&)>& seen);
>
> std::uint64_t mixed(std::uint64_t h, std::uint64_t v);
>
> // `prefix` and 128 bits of the hash of the numbers: "FG1-01234567-89abcdef-01234567-89abcdef".
> std::string fingerprint_code(std::string prefix, std::span<const std::int64_t> numbers);
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[OwnVectors]] - `contains` [EXTRACTED]
- [[Pointer]] - `contains` [EXTRACTED]
- [[brepfingerprint.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[graphfingerprint.cpp]] - `imports` [EXTRACTED]
- [[own_frame.cpp]] - `imports` [EXTRACTED]
- [[span_33]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284