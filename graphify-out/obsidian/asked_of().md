---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L444"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# asked_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:444](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:444)

```cpp
Asked asked_of(const Scene& scene) {
  Asked out;
  out.program = scene.program;
  if (scene.faces == nullptr) return out;
  compile::Formula formula;
  std::string why;
  const bool simple = scene.program->leaves.size() <= kMostSimple &&
                      compile::make_formula(*scene.program, formula, why) && formula.plates.empty();
  if (simple || scene.field() == scene.program) return out;
  out.way = Way::Faces;
  out.program = scene.field();
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-field()_1]] - `calls` [INFERRED]
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[dot-run()_15]] - `calls` [EXTRACTED]
- [[Asked]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54