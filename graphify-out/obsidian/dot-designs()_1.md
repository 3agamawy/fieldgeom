---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L412"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .designs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::designs` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:412](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:412)

```text
  bool designs(std::span<const Formula> designs, std::string& why) override {
    use();
    std::vector<prim::formula::Step> steps;
    std::vector<std::size_t> at;
    for (const Formula& d : designs) {
      at.push_back(steps.size());
      steps.insert(steps.end(), d.steps, d.steps + d.count);
    }
    const prim::formula::Step* all_steps = run_.put(steps_, steps);
    std::vector<Formula> views(designs.begin(), designs.end());
    for (std::size_t i = 0; i < views.size(); ++i) {
      views[i].steps = all_steps + at[i];
    }
    run_.put(designs_, views);
    design_count_ = run_.ok() ? views.size() : 0;
    most_steps_ = 0;
    for (const Formula& v : views) {
      most_steps_ = std::max<std::size_t>(most_steps_, v.count);
    }
    why = run_.why();
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_3]] - `calls` [INFERRED]
- [[dot-use()_5]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Engine]] - `method` [EXTRACTED]
- [[Formula_2]] - `references` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]
- [[span_5]] - `references` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131