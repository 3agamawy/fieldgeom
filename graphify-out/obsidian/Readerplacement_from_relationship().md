---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L561"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Reader::placement_from_relationship()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placement_from_relationship` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:561](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:561)

```cpp
// The placement that a relationship between two representations states for a component.
// `child_group` and `parent_group` are the shapes of the two products, where they have one.
bool Reader::placement_from_relationship(Inst rr, std::uint32_t child_group,
                                         std::uint32_t parent_group, Transform& t,
                                         std::uint32_t& child_rep_group) {
  const Inst r1 = follow(rr, a_.rep_1, kAtOrigin);
  const Inst r2 = r1 == kNoInst ? kNoInst : follow(rr, a_.rep_2, kAtOrigin);
  const Inst op = r2 == kNoInst ? kNoInst : follow(rr, a_.transformation_operator, kAtOrigin);
  if (op == kNoInst) return false;
  if (!is(op, Ent::ITEM_DEFINED_TRANSFORMATION)) {
    diag(Severity::Warning, "step.unsupported_placement", op,
         label(op) + " places a component in a way that is not read", std::string(kAtOrigin));
    reported(op);
    return false;
  }
  const Inst i1 = follow(op, a_.transform_item_1, kAtOrigin);
  const Inst i2 = i1 == kNoInst ? kNoInst : follow(op, a_.transform_item_2, kAtOrigin);
  if (i2 == kNoInst) return false;
  const auto k1 = rep_index_.find(r1);
  const auto k2 = rep_index_.find(r2);
  if (k1 == rep_index_.end() || k2 == rep_index_.end()) {
    not_a_representation(k1 == rep_index_.end() ? r1 : r2, kAtOrigin);
    return false;
  }
  // Which of the two representations is the component's? The product structure decides. Where
  // it cannot, the usual order does: the first is the component's.
  const std::uint32_t g1 = reps_[k1->second].group;
  const std::uint32_t g2 = reps_[k2->second].group;
  bool child_first = true;
  if (g1 != g2 && g1 != child_group && g2 != parent_group) {
    child_first = !(g2 == child_group || g1 == parent_group);
  }
  const Inst child_rep = child_first ? r1 : r2;
  const Inst parent_rep = child_first ? r2 : r1;
  // Which item lies in which representation? As a rule each lies in the representation that
  // stands at the same position.
  Inst child_item = child_first ? i1 : i2;
  Inst parent_item = child_first ? i2 : i1;
  const bool in_place =
      rep_has_item(child_rep, child_item) && rep_has_item(parent_rep, parent_item);
  const bool crossed = rep_has_item(child_rep, parent_item) && rep_has_item(parent_rep, child_item);
  if (crossed && !in_place) std::swap(child_item, parent_item);
  if (!child_first || child_item != i1) {
    diag(Severity::Warning, "step.placement_order", rr,
         label(rr) +
             " names the assembly's representation or placement first and the "
             "component's second, against the usual order",
         "which is which was decided from the products and from where each placement is listed");
  }
  Frame3 child_frame;
  Frame3 parent_frame;
  const Placement pc = placement_frame(child_item, context_of(child_rep), child_frame);
  const Placement pp = pc == Placement::Ok
                           ? placement_frame(parent_item, context_of(parent_rep), parent_frame)
                           : Placement::Ok;
  if (pc != Placement::Ok || pp != Placement::Ok) {
    if (pc == Placement::Failed || pp == Placement::Failed) {
      const bool first = (pc != Placement::Ok ? child_item : parent_item) == i1;
      unusable(op, first ? a_.transform_item_1 : a_.transform_item_2, first ? i1 : i2, kAtOrigin);
    }
    return false;
  }
  t = compose(parent_frame, inverse(child_frame));
  child_rep_group = child_first ? g1 : g2;
  use(rr);
  use(op);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-context_of()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-not_a_representation()]] - `calls` [EXTRACTED]
- [[dot-placement_frame()]] - `calls` [EXTRACTED]
- [[dot-rep_has_item()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Transform_3]] - `references` [EXTRACTED]
- [[compose()_1]] - `calls` [INFERRED]
- [[inverse()_1]] - `calls` [INFERRED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity