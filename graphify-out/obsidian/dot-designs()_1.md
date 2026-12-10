---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L526"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .designs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::designs` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:526](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:526)

```text
  bool designs(std::span<const Formula> designs, std::string& why) override {
    use();
    std::vector<prim::formula::Step> steps;
    std::vector<prim::formula::Edge> edges(1);  // never empty: without any the pointer is still one
    std::vector<std::size_t> at;
    std::vector<std::size_t> edges_at;
    for (const Formula& d : designs) {
      at.push_back(steps.size());
      steps.insert(steps.end(), d.steps, d.steps + d.count);
      edges_at.push_back(edges.size());
      edges.insert(edges.end(), d.edges, d.edges + d.edge_count);
    }
    edges.emplace_back();
    const prim::formula::Step* all_steps = run_.put(steps_, steps);
    const prim::formula::Edge* all_edges = run_.put(edges_, edges);
    const std::size_t cells = designs.size() * prim::formula::kMapCells;
    map_.resize(cells);
    std::vector<Formula> views(designs.begin(), designs.end());
    for (std::size_t i = 0; i < views.size(); ++i) {
      views[i].steps = all_steps + at[i];
      views[i].edges = views[i].edges != nullptr ? all_edges + edges_at[i] : nullptr;
      views[i].map =
          views[i].cell[0] > 0.0F ? map_.data() + i * prim::formula::kMapCells : nullptr;
    }
    run_.put(designs_, views);
    for (std::size_t from = 0; from < cells && run_.ok(); from += kBatch) {
      const auto count = static_cast<unsigned>(std::min(kBatch, cells - from));
      map_designs<<<(count + 255U) / 256U, 256>>>(designs_.data(), map_.data(),
                                                  static_cast<unsigned>(from), count);
      run_.check(cudaGetLastError());
      run_.check(cudaDeviceSynchronize());
    }
    design_count_ = run_.ok() ? views.size() : 0;
    most_steps_ = 0;
    rims_ = false;
    for (const Formula& v : views) {
      rims_ = rims_ || v.edges == nullptr || v.spaces != 0U;
      most_steps_ = std::max<std::size_t>(most_steps_, v.count);
    }
    why = run_.why();
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-use()_6]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Engine]] - `method` [EXTRACTED]
- [[Formula_15]] - `references` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[span_3]] - `references` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131