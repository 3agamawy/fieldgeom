---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L177"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::edit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::edit` · in [[document.cpp]] · [src/api/document.cpp:177](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:177)

```cpp
bool Document::edit(std::uint32_t solid, std::uint32_t index, const feature::RoundEdit& edit,
                    std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  const std::shared_ptr<const Scene>& first = scenes_[0];
  if (first == nullptr || first->program == nullptr) {
    why = "the model has no field";
    return false;
  }
  if (first->faces != nullptr) {
    why = "a design is edited through its parameters";
    return false;
  }
  if (solid >= first->solids.size()) {
    why = "the model has no such solid";
    return false;
  }
  const SceneSolid& s = first->solids[solid];
  const brep::FaceSetInfo& info = s.set->info();
  const Vec3 box = info.bounds.hi - info.bounds.lo;
  const double size = std::max({box.x, box.y, box.z});
  const feature::EditPlan plan =
      feature::plan_edit(history_.head(), books_[history_.at()], s.node, recognised(solid), index,
                         edit, size, info.tolerance);
  if (!plan.ok) {
    why = plan.why;
    return false;
  }
  // Tried on a copy first: the history takes the step only when the edited part has a field.
  graph::Shape trial = history_.head();
  Diagnostics found;
  const auto said = [&](const char* otherwise) {
    why = found.items().empty() ? otherwise : found.items()[0].message;
    return false;
  };
  if (!graph::apply(trial, plan.commands, found)) return said("the edit was refused");
  std::shared_ptr<const Scene> next = edited(*scenes_[history_.at()], trial, why);
  if (next == nullptr) return false;
  if (!history_.apply(plan.commands, plan.label, found)) return said("the edit was refused");
  push(std::move(next), plan.book);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-at()_6]] - `calls` [INFERRED]
- [[dot-head()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-push()]] - `calls` [EXTRACTED]
- [[dot-recognised()]] - `calls` [EXTRACTED]
- [[Document]] - `method` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[History]] - `references` [INFERRED]
- [[RoundEdit_4]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[edited()_1]] - `calls` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]
- [[uint32_t_79]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378