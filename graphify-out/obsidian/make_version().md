---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 200"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# make_version()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.cpp]] · [src/api/simulator.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:38)

```cpp
Version make_version(const Simulation& ask, std::size_t row) {
  Version out;
  if (ask.sizes.empty()) {
    out.program = ask.part->program;
  } else {
    std::vector<NewSize> sizes;
    for (std::size_t i = 0; i < ask.sizes.size(); ++i) {
      sizes.push_back({ask.sizes[i], ask.values[row * ask.sizes.size() + i]});
    }
    const std::shared_ptr<const Scene> scene = changed(*ask.part, sizes, out.why);
    if (scene == nullptr) return out;
    out.program = scene->program;
  }
  if (compile::make_formula(*out.program, out.formula, out.why)) {
    compile::make_edges(*out.program, out.formula);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-simulate()_1]] - `calls` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[Version_1]] - `references` [EXTRACTED]
- [[changed()]] - `calls` [INFERRED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[size_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200