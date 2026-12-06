---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L299"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:299](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:299)

```cpp
  void face(FaceCheck& c, Status& s) {
    const Graph& g = shape_.graph;
    const std::string where =
        "face " + std::to_string(c.name.origin.face) + " of " + node_text(g, c.name.origin.node);
    const auto found = leaves_.find(c.name.origin.node.v);
    if (found == leaves_.end()) {
      note(s, State::Broken,
           "its face " + face_text(c.name) + " is on a node that is not a surface of the shape",
           where, "Name a face of a primitive or of an imported solid the shape is built from.");
      return;
    }
    const std::uint32_t wanted =
        options_.sectors * static_cast<std::uint32_t>(found->second.size());
    bool round = true;
    bool sampled = true;
    for (const std::uint32_t index : found->second) {
      const compile::Leaf& leaf = program_->leaves[index];
      const std::uint32_t count = face_count(*program_, leaf);
      if (c.name.origin.face >= count || !face_exists(leaf, c.name.origin.face)) {
        note(s, State::Broken,
             "its face " + face_text(c.name) + " names a face the node does not have (it has " +
                 std::to_string(count) + ")",
             where, "Name one of the node's faces.");
        return;
      }
      const LeafTally& tally = sampled_leaf(index);
      const Tally& t = tally.faces[c.name.origin.face];
      sampled = sampled && tally.sampled;
      round = round && has_axis(leaf.kind);
      c.samples += t.samples;
      c.shown += t.shown;
      c.covered += t.covered;
      c.unknown += t.unknown;
      c.bound_only += t.bound_only;
      for (std::uint32_t k = 0; k < t.has.size(); ++k) {
        c.sectors += t.has[k];
        c.sectors_shown += t.shows[k];
      }
    }
    c.resolved = true;
    c.checked = sampled && c.samples != 0 && c.unknown == 0;
    const std::string name = face_text(c.name);
    if (!c.checked) {
      note(s, State::NotChecked,
           c.unknown != 0 ? "the field gives no answer at " + std::to_string(c.unknown) + " of " +
                                std::to_string(c.samples) + " points of its face " + name
                          : "no point could be put on its face " + name,
           where,
           "Nothing to do in the model: this face cannot be looked at with the field as it is.");
      return;
    }
    switch (c.expect) {
      case Expect::Some:
        if (c.shown == 0 && c.covered != 0) {
          note(s, State::NotChecked,
               "its face " + name +
                   " lies exactly where another face lies, and that one has the "
                   "name there",
               where, "Let the feature reach into the part instead of touching it.");
        } else if (c.shown == 0) {
          note(s, State::Broken, "its face " + name + " shows nowhere on the part", where,
               "Move or resize the feature so that it meets the part, or remove it.");
        }
        break;
      case Expect::Ring:
        if (!round) {
          c.checked = false;
          note(s, State::NotChecked,
               "whether its face " + name +
                   " goes all the way round can only be looked at on a "
                   "round face of a primitive",
               where, "Nothing to do in the model.");
        } else if (c.sectors_shown == 0) {
          note(s, State::Broken, "its face " + name + " shows nowhere on the part", where,
               "Move or resize the feature so that it meets the part, or remove it.");
        } else if (c.sectors_shown != wanted) {
          note(s, State::Changed,
               "its face " + name + " no longer goes all the way round: it is open on " +
                   std::to_string(wanted - c.sectors_shown) + " of " + std::to_string(wanted) +
                   " sides, so it breaks out of the part",
```
*… 17 more lines: [src/feature/check.cpp:299-395](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:299)*
<!-- context:end -->

## Connections
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[dot-sampled_leaf()]] - `calls` [EXTRACTED]
- [[Checker]] - `method` [EXTRACTED]
- [[FaceCheck]] - `references` [EXTRACTED]
- [[Status_5]] - `references` [EXTRACTED]
- [[face_count()_1]] - `calls` [EXTRACTED]
- [[face_exists()]] - `calls` [EXTRACTED]
- [[face_text()_1]] - `calls` [EXTRACTED]
- [[has_axis()]] - `calls` [EXTRACTED]
- [[node_text()_1]] - `calls` [EXTRACTED]
- [[note()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds