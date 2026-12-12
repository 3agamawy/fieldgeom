---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Community 267"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# History

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History` · in [[history.h]] · [include/fieldgeom/graph/history.h:73](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/history.h:73)

```cpp
// The revisions of one shape. Applying after an undo drops the revisions that were undone: the
// architecture's branches are not kept yet.
class History {
 public:
  explicit History(Shape first);

  const Shape& head() const { return revisions_[at_]; }
  // One entry: several commands that belong together are one step of undo.
  bool apply(std::span<const Command> commands, std::string_view label, Diagnostics& found);
  bool apply(const Command& command, Diagnostics& found);
  bool undo();  // false when there is nothing before
  bool redo();  // false when there is nothing after

  std::size_t at() const { return at_; }                  // 0: the first shape
  std::size_t size() const { return revisions_.size(); }  // revisions, the first included
  std::string_view label(std::size_t revision) const { return labels_[revision]; }

 private:
  std::vector<Shape> revisions_;
  std::vector<std::string> labels_;
  std::size_t at_ = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-apply()]] - `method` [EXTRACTED]
- [[dot-at()_6]] - `method` [EXTRACTED]
- [[dot-head()]] - `method` [EXTRACTED]
- [[dot-label()_3]] - `method` [EXTRACTED]
- [[dot-redo()_1]] - `method` [EXTRACTED]
- [[dot-size()_3]] - `method` [EXTRACTED]
- [[dot-undo()_1]] - `method` [EXTRACTED]
- [[Documentedit()]] - `references` [INFERRED]
- [[Documentredo()]] - `references` [INFERRED]
- [[Documentset()]] - `references` [INFERRED]
- [[Documentundo()]] - `references` [INFERRED]
- [[Historyapply()]] - `method` [EXTRACTED]
- [[Historyredo()]] - `method` [EXTRACTED]
- [[Historyundo()]] - `method` [EXTRACTED]
- [[Shape_16]] - `references` [EXTRACTED]
- [[TEST()_4]] - `references` [EXTRACTED]
- [[history.h]] - `contains` [EXTRACTED]
- [[labels__1]] - `defines` [EXTRACTED]
- [[revisions_]] - `defines` [EXTRACTED]
- [[size_t_38]] - `references` [EXTRACTED]
- [[string_73]] - `references` [EXTRACTED]
- [[vector_91]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267