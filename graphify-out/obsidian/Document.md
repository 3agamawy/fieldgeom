---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 190"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Document

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document` · in [[document.h]] · [include/fieldgeom/api/document.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:56)

```cpp
class Document {
 public:
  // Never null. A scene without a field gives a document that refuses every edit.
  static std::shared_ptr<Document> open(std::shared_ptr<const Scene> scene);

  std::shared_ptr<const Scene> scene() const;  // where the user is now
  // The scene and the state number of one moment, for whoever stamps a result with both.
  struct Now {
    std::shared_ptr<const Scene> scene;
    std::uint64_t state = 0;
  };
  Now now() const;
  std::uint64_t state() const;                    // see above
  std::size_t at() const;                         // 0: the model as it was opened
  std::size_t size() const;                       // scenes in the row
  std::string label(std::size_t revision) const;  // what made it: "resize hole"
  bool design() const;                            // a shape file: it has parameters

  // A design: other values for some of its parameters. False, with `why`: nothing changed.
  bool set(std::span<const NewSize> sizes, std::string& why);

  // An import: the round features of every solid, with what each is now. Recognised once, the
  // first time they are asked for.
  std::vector<RoundEntry> round_features() const;
  // One edit of feature number `index` of solid number `solid`. False, with `why`: refused,
  // and nothing changed.
  bool edit(std::uint32_t solid, std::uint32_t index, const feature::RoundEdit& edit,
            std::string& why);

  bool undo();  // false: nothing before
  bool redo();  // false: nothing after

  // The round features as JSON, the same for every client:
  //   {"state": 3, "recognized": 8, "ambiguous": 0, "unsupported": 3, "features": [...]}
  // Each feature is what feature::write_json gives, with "solid", "index" and "now".
  std::string round_features_json() const;
  // The same object written into a larger answer.
  void write_round_features(JsonWriter& w) const;

 private:
  explicit Document(std::shared_ptr<const Scene> scene);
  const feature::RoundFeatures& recognised(std::uint32_t solid) const;
  void push(std::shared_ptr<const Scene> scene, feature::EditBook book);

  mutable std::mutex mutex_;
  graph::History history_;
  std::vector<std::shared_ptr<const Scene>> scenes_;  // one a revision of the history
  std::vector<feature::EditBook> books_;
  std::uint64_t state_ = 0;
  mutable std::vector<feature::RoundFeatures> recognised_;  // per solid of the scene
  mutable std::vector<char> recognised_done_;
};
```
<!-- context:end -->

## Connections
- [[27. Dirty, re-check needed_1]] - `references` [INFERRED]
- [[27. A dirty, re-check needed mark on earlier results after an edit]] - `references` [INFERRED]
- [[dot-at()]] - `method` [EXTRACTED]
- [[dot-design()]] - `method` [EXTRACTED]
- [[dot-doc()]] - `references` [EXTRACTED]
- [[dot-document()_1]] - `references` [INFERRED]
- [[dot-edit()]] - `method` [EXTRACTED]
- [[dot-edit()_2]] - `references` [INFERRED]
- [[dot-fingerprint()]] - `references` [INFERRED]
- [[dot-label()]] - `method` [EXTRACTED]
- [[dot-open()]] - `method` [EXTRACTED]
- [[dot-push()]] - `method` [EXTRACTED]
- [[dot-recognised()]] - `method` [EXTRACTED]
- [[dot-redo()]] - `method` [EXTRACTED]
- [[dot-round_features()]] - `method` [EXTRACTED]
- [[dot-round_features_json()]] - `method` [EXTRACTED]
- [[dot-scene()]] - `method` [EXTRACTED]
- [[dot-set()]] - `method` [EXTRACTED]
- [[dot-set()_3]] - `references` [INFERRED]
- [[dot-size()]] - `method` [EXTRACTED]
- [[dot-state()]] - `method` [EXTRACTED]
- [[dot-stepped()]] - `references` [INFERRED]
- [[dot-undo()]] - `method` [EXTRACTED]
- [[dot-undo()_3]] - `references` [INFERRED]
- [[dot-write_round_features()]] - `method` [EXTRACTED]
- [[Documentat()]] - `method` [EXTRACTED]
- [[Documentdesign()]] - `method` [EXTRACTED]
- [[Documentedit()]] - `method` [EXTRACTED]
- [[Documentlabel()]] - `method` [EXTRACTED]
- [[Documentopen()]] - `method` [EXTRACTED]
- [[Documentpush()]] - `method` [EXTRACTED]
- [[Documentrecognised()]] - `method` [EXTRACTED]
- [[Documentredo()]] - `method` [EXTRACTED]
- [[Documentround_features()]] - `method` [EXTRACTED]
- [[Documentround_features_json()]] - `method` [EXTRACTED]
- [[Documentscene()]] - `method` [EXTRACTED]
- [[Documentset()]] - `method` [EXTRACTED]
- [[Documentsize()]] - `method` [EXTRACTED]
- [[Documentstate()]] - `method` [EXTRACTED]
- [[Documentundo()]] - `method` [EXTRACTED]
- [[Documentwrite_round_features()]] - `method` [EXTRACTED]
- [[EditBook]] - `references` [EXTRACTED]
- [[History_2]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Now]] - `method` [EXTRACTED]
- [[Report]] - `references` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[Scene_16]] - `references` [EXTRACTED]
- [[books_]] - `defines` [EXTRACTED]
- [[document.h]] - `contains` [EXTRACTED]
- [[entry()_1]] - `references` [EXTRACTED]
- [[features_json()]] - `references` [EXTRACTED]
- [[history_]] - `defines` [EXTRACTED]
- [[mutex_5]] - `references` [EXTRACTED]
- [[mutex__6]] - `defines` [EXTRACTED]
- [[open()_1]] - `references` [EXTRACTED]
- [[recognised_done_]] - `defines` [EXTRACTED]
- [[report_of()]] - `references` [EXTRACTED]
- [[scenes_]] - `defines` [EXTRACTED]
- [[shared_ptr_16]] - `references` [EXTRACTED]
- [[uint64_t_22]] - `references` [EXTRACTED]
- [[vector_48]] - `references` [EXTRACTED]
- [[write_round()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190