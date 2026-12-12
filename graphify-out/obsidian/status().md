---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L374"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# status()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:374](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:374)

```cpp
RoundStatus status(const graph::Shape& shape, const EditBook& book, std::size_t edit,
                   const compile::Resources& resources) {
  RoundStatus out;
  if (edit >= book.edits.size()) return out;  // never edited: as imported
  const EditedRound& e = book.edits[edit];
  const RoundFeature& f = e.imported;
  const auto top = book.top.find(e.solid.v);
  const Local whole = local(shape, top == book.top.end() ? e.last : top->second, resources);
  const Local before = local(shape, e.below, resources);   // the solid before this feature's edit
  const Local between = local(shape, e.first, resources);  // without the imported feature
  if (whole.program == nullptr || before.program == nullptr || between.program == nullptr) {
    out.state = EditState::Broken;
    out.reason = "the edited part has no field";
    return out;
  }
  const auto ask = [&](const Local& where, const Vec3& p) {
    ++out.asked;
    const eval::Sample s = eval::evaluate(*where.program, p).sample;
    out.bound_only += s.status == eval::Status::BoundOnly ? 1 : 0;
    return s;
  };
  const auto on = [](const Local& where, const eval::Sample& s) {
    return s.status != eval::Status::Unknown && std::abs(s.value) <= where.on + s.error_bound;
  };
  const std::string what = what_of(f);

  // 1. What takes the imported feature away must stay inside what it replaces. The plug of a
  // hole lies in the material round the hole: a place of it that was in the open before reaches
  // another opening. What cuts a boss off lies in the open round the boss: a place of it that
  // was in the material reaches something that stands next to the boss.
  for (const Vec3& p : ring_places(f.from, f.to, f.radius + e.over)) {
    const eval::Sample s = ask(before, p);
    const bool in_material = s.status != eval::Status::Unknown && s.value < -s.error_bound;
    const bool in_open = s.status != eval::Status::Unknown && s.value > s.error_bound;
    if (f.material ? !in_open : !in_material) touch(out.touched, s.patch);
  }
  const bool neighbour = !out.touched.empty();

  // 2. The imported wall must show no more, unless the edit left the feature where it was with
  // the size it had.
  std::uint32_t old_shown = 0;
  for (const Vec3& p : ring_places(f.from, f.to, f.radius)) {
    const eval::Sample s = ask(whole, p);
    if (on(whole, s) && s.patch.node() == e.solid.v) ++old_shown;
  }

  // 3. The new wall: every place of it is on the part and carries the edit's own record.
  if (!e.removed) {
    const NodeId wall = e.maker_leaves[0];
    for (const Vec3& p : ring_places(f.from + e.shift, f.to + e.shift, e.radius)) {
      ++out.places;
      const eval::Sample s = ask(whole, p);
      if (on(whole, s) && s.patch.node() == wall.v && s.patch.face() == kSide) {
        ++out.shown;
        continue;
      }
      // Not there. Either the place was in the open before the cut (a hole) or is buried now
      // (a boss): the face nearest to it says what the edit ran into.
      const eval::Sample was = ask(between, p);
      touch(out.touched, f.material ? s.patch : was.patch.none() ? s.patch : was.patch);
    }
  }
  std::sort(out.touched.begin(), out.touched.end(),
            [](const PatchId& a, const PatchId& b) { return a.bits < b.bits; });

  const std::string reaches = "it reaches " + std::to_string(out.touched.size()) +
                              (out.touched.size() == 1 ? " other face" : " other faces");
  if (old_shown != 0) {
    out.state = EditState::Broken;
    out.reason = "the wall of the imported " + what + " still shows at " +
                 std::to_string(old_shown) + " of " + std::to_string(3 * kSectors) + " places";
    return out;
  }
  if (e.removed) {
    out.state = neighbour ? EditState::Ambiguous : EditState::Changed;
    out.reason =
        neighbour ? "removed, and " +
                        (f.material ? std::string("what cuts it off") : std::string("its plug")) +
                        " meets something next to it: " + reaches
                  : "removed";
```
*… 21 more lines: [src/feature/edit.cpp:374-474](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:374)*
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-none()]] - `calls` [INFERRED]
- [[EditBook]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[RoundStatus]] - `references` [EXTRACTED]
- [[Shape_7]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[ring_places()]] - `calls` [EXTRACTED]
- [[size_t_22]] - `references` [EXTRACTED]
- [[touch()_1]] - `calls` [EXTRACTED]
- [[what_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172