---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Expected Face Loops"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# feature/check.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/feature/check.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h) · 88 lines

Recent commits:

- 2026-12-05 · `b303582d` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What state each feature is in, worked out from the graph and the field. Nothing here is
// stored: after every edit the answer is asked for again (docs/specs/P2.md, section 9).
//
// How a face is checked. There is no B-rep to look a face up in, so the field is asked: seeded
// points around the face's leaf are moved onto the leaf's surface, and at each such point the
// whole shape is evaluated. A point "shows" when it lies on the surface of the finished part
// (within kOnSurface plus the error bound of the answer) and the answer names this very face.
// A round face is also cut into sectors around its axis, to tell a full ring from an open one.
// This is sampling, and it has a limit: an opening is seen only when a whole sector shows no
// sample, so one narrower than two sectors can be missed, and so can a face smaller than the
// spacing of the samples. The numbers of every check are in the result.
```

> [!abstract]- Full source (88 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // What state each feature is in, worked out from the graph and the field. Nothing here is
> // stored: after every edit the answer is asked for again (docs/specs/P2.md, section 9).
> //
> // How a face is checked. There is no B-rep to look a face up in, so the field is asked: seeded
> // points around the face's leaf are moved onto the leaf's surface, and at each such point the
> // whole shape is evaluated. A point "shows" when it lies on the surface of the finished part
> // (within kOnSurface plus the error bound of the answer) and the answer names this very face.
> // A round face is also cut into sectors around its axis, to tell a full ring from an open one.
> // This is sampling, and it has a limit: an opening is seen only when a whole sector shows no
> // sample, so one narrower than two sectors can be missed, and so can a face smaller than the
> // spacing of the samples. The numbers of every check are in the result.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace fg::feature {
>
> // A point this close to the surface of the part counts as on it, in mm.
> inline constexpr double kOnSurface = 1e-9;
>
> enum class State : std::uint8_t {
>   Ok,          // every rule of its kind was checked and holds
>   Changed,     // it is there, but no longer what it was declared as
>   Broken,      // a face it needs is not on the part, or a name leads nowhere
>   NotChecked,  // nothing wrong was found, but not every rule could be checked
>   Waiting,     // its maker is suppressed
>   Missing,     // its maker was deleted
> };
> std::string_view state_name(State);
>
> // What was found for one named face.
> struct FaceCheck {
>   graph::FaceName name;
>   graph::Expect expect = graph::Expect::Some;
>   bool resolved = false;         // the name leads to a face of a leaf of the shape
>   bool checked = false;          // samples were taken and every one had an answer
>   std::uint32_t samples = 0;     // points on the face
>   std::uint32_t shown = 0;       // of them, on the part and named as this face
>   std::uint32_t covered = 0;     // on the part, but another face that lies in the same place wins
>   std::uint32_t unknown = 0;     // the field gave no bound there
>   std::uint32_t bound_only = 0;  // of shown and covered: answered with a bound only
>   std::uint32_t sectors = 0;     // Ring: sectors around the axis that hold a sample
>   std::uint32_t sectors_shown = 0;
> };
>
> struct Status {
>   graph::FeatureId feature;
>   State state = State::NotChecked;
>   std::string what;    // what failed; empty when ok
>   std::string where;   // on which node or face
>   std::string remedy;  // what to do about it
>   std::vector<FaceCheck> faces;
> };
>
> struct CheckOptions {
>   std::uint32_t samples = 20000;          // seeded points per leaf of a primitive
>   std::uint32_t imported_samples = 4000;  // per imported solid, which answers more slowly
>   std::uint32_t sectors = 72;             // 5 degrees each
>   std::uint64_t seed = 0x5eed'2c25;
> };
>
> // The state of every feature, in the order of the features. `program` is the compiled shape, or
> // null when it cannot be compiled: then only what the graph alone shows is reported.
> std::vector<Status> check(const graph::Shape& shape, const compile::Program* program,
>                           const CheckOptions& options = {});
>
> // Every surface of the shape, once: each face of each leaf that is part of it. A face is either
> // in a feature (named by it, or under one of its makers) or unrecognised. There is no third list.
> struct Coverage {
>   struct Face {
>     graph::FaceOrigin face;
>     graph::Owner owner;  // feature id 0 in `unrecognised`
>   };
>   std::vector<Face> in_features;
>   std::vector<Face> unrecognised;
> };
> Coverage coverage(const graph::Shape& shape, const compile::Program& program);
>
> }  // namespace fg::feature
> ```
<!-- context:end -->

## Connections
- [[CheckOptions]] - `contains` [EXTRACTED]
- [[Coverage]] - `contains` [EXTRACTED]
- [[FaceCheck]] - `contains` [EXTRACTED]
- [[L15 a new module, feature (fgfeature), above eval and beside query in the layering]] - `rationale_for` [INFERRED]
- [[L3 the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do]] - `rationale_for` [INFERRED]
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `rationale_for` [INFERRED]
- [[State]] - `contains` [EXTRACTED]
- [[Status]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[featurecheck.cpp]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[string_view_32]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops