---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 82"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# scene.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/api/scene.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h) · 107 lines

Recent commits:

- 2026-12-07 · `ff5a1bbd8` · Engine: designed parts give exact distances and run on the GPU
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature
- 2026-12-05 · `bfdd35604` · api, fg: a shape file loads, is probed and is cut like a STEP file
- 2026-12-05 · `83c345c0e` · api: a scene, an import as one field with its assembly (P2 step 9)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A scene: an import turned into one field (docs/ARCHITECTURE.md, sections 4.9 and 9). Every
// solid becomes one FaceSet node, a part is the union of its solids, and an assembly is a union of
// Transform nodes over the nodes of the components it uses. A part that is used many times is
// stored once: its uses are Transform nodes that share it.
//
// The scene also keeps what turns a result back into the words of the file: which part, which
// face and which occurrence a PatchId stands for.
//
// Nothing is repaired and nothing fails silently. A solid that cannot be evaluated exactly stays
// in the field with the status its face set gives it, and the diagnostics say why.
```

> [!abstract]- Full source (107 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A scene: an import turned into one field (docs/ARCHITECTURE.md, sections 4.9 and 9). Every
> // solid becomes one FaceSet node, a part is the union of its solids, and an assembly is a union of
> // Transform nodes over the nodes of the components it uses. A part that is used many times is
> // stored once: its uses are Transform nodes that share it.
> //
> // The scene also keeps what turns a result back into the words of the file: which part, which
> // face and which occurrence a PatchId stands for.
> //
> // Nothing is repaired and nothing fails silently. A solid that cannot be evaluated exactly stays
> // in the field with the status its face set gives it, and the diagnostics say why.
> #pragma once
>
> #include <cstdint>
> #include <limits>
> #include <memory>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/io/importer.h"
>
> namespace fg::api {
>
> // One solid of the import and the node that stands for it.
> struct SceneSolid {
>   std::uint32_t part = 0;   // index into ImportResult::parts
>   std::uint32_t solid = 0;  // index into the part's Model::solids
>   graph::NodeId node;       // its FaceSet node
>   std::shared_ptr<const brep::FaceSet> set;
> };
>
> // One use of a component inside another and the Transform node that stands for it.
> struct SceneOccurrence {
>   graph::NodeId node;
>   std::uint32_t parent = 0;  // index into Assembly::components: the component that uses
>   std::uint32_t child = 0;   // index into that component's children
> };
>
> struct Scene {
>   io::ImportResult import;
>   graph::Graph graph;
>   graph::NodeId root;  // v == 0: the import holds no solid
>   // What the graph's nodes are called as a design: features, their face names and datums. Only
>   // a shape file holds any. An import starts with none, and every face of it is unrecognised.
>   graph::Features features;
>   std::vector<graph::NodeId> components;  // per component of the assembly. v == 0: holds no solid
>   std::vector<SceneSolid> solids;         // in the order of the parts, then of their solids
>   std::vector<SceneOccurrence> occurrences;
>   // The compiled field. Null when there is nothing to evaluate: the diagnostics say why.
>   std::shared_ptr<const compile::Program> program;
>   // A shape file only: the same part as one solid with exact distances
>   // (fieldgeom/boundary/table.h). Null when its faces could not be worked out: scene.no_faces in
>   // the diagnostics says why.
>   std::shared_ptr<const compile::Program> exact;
>   // What to ask about distances. The engine's jobs ask program first where that is quicker.
>   const std::shared_ptr<const compile::Program>& field() const {
>     return exact != nullptr ? exact : program;
>   }
>   // What building the field found, after the import's own diagnostics: face_set.* for what a
>   // solid cannot answer, scene.empty for an import without a solid, scene.too_many_placements,
>   // scene.part_not_placed, scene.bad_occurrence.
>   Diagnostics diagnostics;
> };
>
> // Every placed solid is a leaf of the program, and a file can place far more solids than it has
> // lines. Beyond this many no field is built: scene.too_many_placements.
> inline constexpr std::uint64_t kMaxPlacedSolids = 200'000;
> inline constexpr std::uint32_t kNoComponent = std::numeric_limits<std::uint32_t>::max();
>
> // Builds the field of an import. Null only when the job was cancelled.
> std::shared_ptr<const Scene> build_scene(io::ImportResult import, JobContext& job);
>
> // The field of a shape file (fieldgeom/graph/shape.h): the graph as the file holds it, with
> // nothing imported. A file that cannot be read gives a scene without a program, and the scene's
> // diagnostics say why. Null only when the job was cancelled.
> std::shared_ptr<const Scene> shape_scene(std::string_view text, std::string name, JobContext& job);
>
> // Where the scene's imported solids are found by the compiler.
> compile::Resources resources(const Scene& scene);
>
> // What a patch is, in the words of the file.
> struct PatchInfo {
>   bool known = false;       // false: the patch does not belong to a solid of this scene
>   std::uint32_t part = 0;   // index into ImportResult::parts
>   std::uint32_t solid = 0;  // index into the part's Model::solids
>   std::uint32_t face = 0;   // index into the part's Model::faces
>   bool has_face = false;    // false: the result names no face (far from every face, or unknown)
>   std::uint32_t root = kNoComponent;  // the root component the patch is under, when there is one
>   std::vector<std::uint32_t> path;    // indices into Scene::occurrences, from the root down
> };
> PatchInfo describe(const Scene& scene, const eval::PatchId& patch);
> // The occurrence a path entry stands for.
> const io::Occurrence& occurrence(const Scene& scene, std::uint32_t index);
> // The names along a path, root first, joined by '/': "pinset_1/pin_2". Empty for a part that is
> // placed by nothing. An occurrence without a name shows as '#' and its entity id.
> std::string path_text(const Scene& scene, const PatchInfo& info);
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[PatchInfo]] - `contains` [EXTRACTED]
- [[Scene]] - `contains` [EXTRACTED]
- [[SceneOccurrence]] - `contains` [EXTRACTED]
- [[SceneSolid]] - `contains` [EXTRACTED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[assembly_test.cpp]] - `imports` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[determinism_test.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[engine_race.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[memory_1]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[scene.cpp]] - `imports` [EXTRACTED]
- [[speed_check.cpp]] - `imports` [EXTRACTED]
- [[string_92]] - `imports` [EXTRACTED]
- [[string_view_33]] - `imports` [EXTRACTED]
- [[vector_95]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82