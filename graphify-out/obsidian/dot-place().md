---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 187"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# .place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::place` · in [[simulator.h]] · [src/api/simulator.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:48)

```cpp
  bool place(const Scene& scene, const Frame3& at, std::uint32_t what, std::vector<Stands>& all,
             std::string& why) const;
```

Defined at [src/api/simulator.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:71):

```cpp
bool Simulator::place(const Scene& scene, const Frame3& at, std::uint32_t what,
                      std::vector<Stands>& all, std::string& why) const {
  const std::string who =
      what == 0 ? "the part" : "number " + std::to_string(what) + " of what stands around it";
  const std::shared_ptr<const compile::Program> program =
      scene.faces != nullptr ? scene.exact() : scene.program;
  if (program == nullptr) {
    why = who + (scene.faces != nullptr ? " has no faces: " + scene.faces->failed()
                                        : std::string(" has no field"));
    return false;
  }
  for (const compile::Instr& i : program->tape) {
    if (i.op != compile::Op::Leaf && i.op != compile::Op::Min) {
      why = who + " is more than solids in their places";
      return false;
    }
  }
  for (std::uint32_t i = 0; i < program->leaves.size(); ++i) {
    const compile::Leaf& leaf = program->leaves[i];
    Frame3 own;
    if (leaf.kind != compile::LeafKind::FaceSet || !frame_of(leaf.place, own)) {
      why = who + " is more than solids in their places";
      return false;
    }
    Frame3 in_world = compose(at, own);
    all.push_back({program, i, what, program->face_sets[leaf.resource].get(), in_world});
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-exact()_1]] - `calls` [INFERRED]
- [[dot-hold_against_the_formula()]] - `calls` [INFERRED]
- [[dot-join()_2]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[DesignFaces]] - `references` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Scene_14]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[compose()]] - `calls` [INFERRED]
- [[frame_of()_1]] - `calls` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]
- [[vector_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187