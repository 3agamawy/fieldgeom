---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 14"
location: "L474"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# check_identity()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:474](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:474)

```cpp
// Every surface must have a name that fits the provenance record (fieldgeom/core/patch_id.h). A
// shape beyond its limits is refused here, so that no record is ever cut short. One diagnostic for
// each kind of limit, at the first leaf that is beyond it.
void check_identity(const Graph& g, const Program& program, std::vector<Diagnostic>& found) {
  bool said[3] = {false, false, false};
  const auto refuse = [&](int which, NodeId at, const std::string& what, std::uint64_t is,
                          std::uint64_t most) {
    if (said[which]) return;
    said[which] = true;
    Diagnostic d;
    d.severity = Severity::Error;
    d.code = "identity.limit";
    d.entity_id = at.v;
    if (const Node* n = g.find(at)) d.entity_type = std::string(graph::kind_name(n->kind));
    d.message = what + " is " + std::to_string(is) +
                ", and the identity of a surface holds at most " + std::to_string(most);
    d.effect = "The shape is not compiled: its surfaces could not all be told apart.";
    found.push_back(std::move(d));
  };
  const auto check = [&](NodeId at, std::uint64_t node, std::uint64_t faces,
                         std::uint64_t instance) {
    if (node > PatchId::kMaxOp)
      refuse(0, at, "the id of a node that owns a surface", node, PatchId::kMaxOp);
    // The largest face number says "no face", so there is room for one face less.
    if (faces > PatchId::kNoFace)
      refuse(1, at, "the number of faces of one solid's model", faces, PatchId::kNoFace);
    if (instance > PatchId::kMaxParent) {
      refuse(2, at, "the number of placements", instance, PatchId::kMaxParent);
    }
  };
  for (const Leaf& leaf : program.leaves) {
    std::uint64_t faces = 0;
    if (leaf.kind == LeafKind::FaceSet && leaf.resource < program.face_sets.size() &&
        program.face_sets[leaf.resource] != nullptr) {
      faces = program.face_sets[leaf.resource]->info().model_faces;
    }
    if (leaf.kind == LeafKind::Sweep && leaf.resource < program.sweeps.size()) {
      // The record of a swept surface holds the move, the stage of the tool and the sweep.
      const sweep::Swept& swept = *program.sweeps[leaf.resource];
      if (swept.moves().size() > PatchId::kMaxOp + 1) {
        refuse(0, leaf.source, "the number of moves of one sweep", swept.moves().size(),
               PatchId::kMaxOp + 1);
      }
      if (swept.tool().stages.size() > kSweepStages) {
        refuse(1, leaf.source, "the number of stages of one tool", swept.tool().stages.size(),
               kSweepStages);
      }
      if (leaf.resource > PatchId::kMaxParent) {
        refuse(2, leaf.source, "the number of sweeps", leaf.resource, PatchId::kMaxParent);
      }
      continue;
    }
    check(leaf.source, leaf.source.v, faces, leaf.instance);
    if (leaf.from != nullptr) {
      for (const FaceFrom& from : *leaf.from) {
        check(leaf.source, from.source.v, std::uint64_t{from.face} + 1, from.instance);
      }
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-moves()]] - `calls` [INFERRED]
- [[dot-tool()]] - `calls` [INFERRED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[compile()]] - `calls` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[vector_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14