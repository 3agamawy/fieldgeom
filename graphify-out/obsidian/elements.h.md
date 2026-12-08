---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 173"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# elements.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/mesh/elements.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h) · 75 lines

Recent commits:

- 2026-12-06 · `fb17f2e1c` · mesh: the surface of a field as triangles, checked against the field

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The smooth pieces that a shape's surface is cut from: the face of a box, the wall of a
// cylinder, half a sphere. The surface of a whole graph is made of parts of these and of nothing
// else, so a cell of space that only one of them reaches cannot hide an edge or a hole.
//
// Plain float64: these decide where the octree is refined. What is drawn is found and checked
// with the engine's evaluator.
```

> [!abstract]- Full source (75 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The smooth pieces that a shape's surface is cut from: the face of a box, the wall of a
> // cylinder, half a sphere. The surface of a whole graph is made of parts of these and of nothing
> // else, so a cell of space that only one of them reaches cannot hide an edge or a hole.
> //
> // Plain float64: these decide where the octree is refined. What is drawn is found and checked
> // with the engine's evaluator.
> #pragma once
>
> #include <cstdint>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::mesh {
>
> struct Element {
>   enum class Kind : std::uint8_t {
>     Plane,    // v = the plane's four numbers, with its distance moved by the offset
>     BoxPart,  // a face of a box, or a rounded edge or corner of one that was grown
>     Segment,  // turned about z: the line from (v0, v1) to (v2, v3) with the normal (v4, v5)
>     Arc,      // turned about z: the circle about (v0, v1) with the radius v2
>     Blob      // an imported solid, whose faces are not listed here
>   };
>   Kind kind = Kind::Blob;
>   // BoxPart: -1, 0 or +1 per axis, the axes the part faces. Arc: which side of its centre it
>   // keeps to, away from the axis and along it (0: both).
>   signed char side[3] = {0, 0, 0};
>   bool flipped = false;     // the material is on the other side: the leaf is cut away
>   std::uint32_t place = 0;  // the leaf's placement, an index into Elements::places
>   double v[6] = {};
> };
>
> // Where an element is, seen from a point.
> struct Seen {
>   double distance = 0.0;  // to the element, or less
>   Vec3 point;             // the nearest point of the element
>   Vec3 toward;            // unit vector from the seeing point to it
>   Vec3 normal;            // unit vector out of the material there
>   double radius = 0.0;    // the smallest radius of curvature there. Infinite for a flat piece
> };
>
> class Elements {
>  public:
>   explicit Elements(const compile::Program& program);
>
>   std::size_t size() const { return list_.size(); }
>   bool blob(std::uint32_t e) const { return list_[e].kind == Element::Kind::Blob; }
>   // Two pieces of one offset shape run into each other without an edge.
>   bool same_skin(std::uint32_t a, std::uint32_t b) const {
>     return list_[a].place == list_[b].place && places_[list_[a].place].rounded;
>   }
>   Seen see(std::uint32_t e, const Vec3& from) const;
>
>  private:
>   // A leaf in the world, in plain numbers: own = m * p + c, and an own length times `stretch` is
>   // a world length.
>   struct Place {
>     double m[3][3] = {};
>     Vec3 c;
>     double stretch = 1.0;
>     double level = 0.0;  // the surface is where the leaf's distance is this, in the leaf's lengths
>     std::uint32_t leaf = 0;
>     bool rounded = false;
>   };
>   void add_leaf(const compile::Leaf& leaf, std::uint32_t index, double level, bool flipped);
>
>   const compile::Program& program_;
>   std::vector<Place> places_;
>   std::vector<Element> list_;
> };
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[Element]] - `contains` [EXTRACTED]
- [[Elements]] - `contains` [EXTRACTED]
- [[Seen]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[elements.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[surface.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_112]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173