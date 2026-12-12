---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# document.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/api/document.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h) · 109 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// One open model with its history (docs/specs/PHASE_1_5.md, #24 to #27). A scene never changes.
// A document is the row of scenes that edits made of one model, and the place in that row where
// the user is: an edit adds a scene, undo and redo move along the row.
//
// Two kinds of edit, each a list of commands of fieldgeom/graph/history.h and one step of undo:
//   - a design (a shape file): other values for its named parameters
//   - an import: a new size, a new place or the removal of a recognised round feature
//     (fieldgeom/feature/edit.h). The imported solid is never changed and the file is never
//     written.
//
// A change happens in place. The new scene shares with the old one what did not change: the
// imported solids as they were prepared, and for a design the faces that did not move. Nothing
// is read from disk again.
//
// The state number goes up by one with every edit, every undo and every redo, and never goes
// back. Whoever keeps a result (an overlay, a comparison with a scan, a check) remembers the
// number it was made on. A result whose number is not the document's is stale: "dirty, re-check
// needed". An undo back to the scene a result was made on gives a new number, so the result
// stays marked until it is run again (docs/DECISIONS.md, U50).
```

> [!abstract]- Full source (109 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // One open model with its history (docs/specs/PHASE_1_5.md, #24 to #27). A scene never changes.
> // A document is the row of scenes that edits made of one model, and the place in that row where
> // the user is: an edit adds a scene, undo and redo move along the row.
> //
> // Two kinds of edit, each a list of commands of fieldgeom/graph/history.h and one step of undo:
> //   - a design (a shape file): other values for its named parameters
> //   - an import: a new size, a new place or the removal of a recognised round feature
> //     (fieldgeom/feature/edit.h). The imported solid is never changed and the file is never
> //     written.
> //
> // A change happens in place. The new scene shares with the old one what did not change: the
> // imported solids as they were prepared, and for a design the faces that did not move. Nothing
> // is read from disk again.
> //
> // The state number goes up by one with every edit, every undo and every redo, and never goes
> // back. Whoever keeps a result (an overlay, a comparison with a scan, a check) remembers the
> // number it was made on. A result whose number is not the document's is stale: "dirty, re-check
> // needed". An undo back to the scene a result was made on gives a new number, so the result
> // stays marked until it is run again (docs/DECISIONS.md, U50).
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <mutex>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/feature/edit.h"
> #include "fieldgeom/feature/recognise.h"
> #include "fieldgeom/graph/history.h"
>
> namespace fg::api {
>
> // The scene of an import after its shape was edited: the same file and the same prepared solids,
> // with the field of the new graph. Null, with `why`: the edited shape has no field.
> std::shared_ptr<const Scene> edited(const Scene& scene, const graph::Shape& shape,
>                                     std::string& why);
>
> // One round feature of an imported solid, as it was recognised and as it is now.
> struct RoundEntry {
>   std::uint32_t solid = 0;  // index into Scene::solids
>   std::uint32_t index = 0;  // its number among that solid's features
>   feature::RoundFeature feature;
>   feature::RoundStatus status;  // ok when it was never edited
>   bool edited = false;
>   bool removed = false;
>   double radius = 0.0;  // now
>   Vec3 shift;           // now
> };
>
> class Document {
>  public:
>   // Never null. A scene without a field gives a document that refuses every edit.
>   static std::shared_ptr<Document> open(std::shared_ptr<const Scene> scene);
>
>   std::shared_ptr<const Scene> scene() const;  // where the user is now
>   // The scene and the state number of one moment, for whoever stamps a result with both.
>   struct Now {
>     std::shared_ptr<const Scene> scene;
>     std::uint64_t state = 0;
>   };
>   Now now() const;
>   std::uint64_t state() const;                    // see above
>   std::size_t at() const;                         // 0: the model as it was opened
>   std::size_t size() const;                       // scenes in the row
>   std::string label(std::size_t revision) const;  // what made it: "resize hole"
>   bool design() const;                            // a shape file: it has parameters
>
>   // A design: other values for some of its parameters. False, with `why`: nothing changed.
>   bool set(std::span<const NewSize> sizes, std::string& why);
>
>   // An import: the round features of every solid, with what each is now. Recognised once, the
>   // first time they are asked for.
>   std::vector<RoundEntry> round_features() const;
>   // One edit of feature number `index` of solid number `solid`. False, with `why`: refused,
>   // and nothing changed.
>   bool edit(std::uint32_t solid, std::uint32_t index, const feature::RoundEdit& edit,
>             std::string& why);
>
>   bool undo();  // false: nothing before
>   bool redo();  // false: nothing after
>
>   // The round features as JSON, the same for every client:
>   //   {"state": 3, "recognized": 8, "ambiguous": 0, "unsupported": 3, "features": [...]}
>   // Each feature is what feature::write_json gives, with "solid", "index" and "now".
>   std::string round_features_json() const;
>   // The same object written into a larger answer.
>   void write_round_features(JsonWriter& w) const;
>
>  private:
>   explicit Document(std::shared_ptr<const Scene> scene);
>   const feature::RoundFeatures& recognised(std::uint32_t solid) const;
>   void push(std::shared_ptr<const Scene> scene, feature::EditBook book);
>
>   mutable std::mutex mutex_;
>   graph::History history_;
>   std::vector<std::shared_ptr<const Scene>> scenes_;  // one a revision of the history
>   std::vector<feature::EditBook> books_;
>   std::uint64_t state_ = 0;
>   mutable std::vector<feature::RoundFeatures> recognised_;  // per solid of the scene
>   mutable std::vector<char> recognised_done_;
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[Document]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[RoundEntry]] - `contains` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[document.cpp]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[features_command.h]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[mutex_17]] - `imports` [EXTRACTED]
- [[native.cpp]] - `imports` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[surface_paths.cpp]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344