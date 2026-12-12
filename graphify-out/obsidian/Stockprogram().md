---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 57"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# Stock::program()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::program` · in [[stock.cpp]] · [src/process/stock.cpp:113](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:113)

```cpp
compile::Compiled Stock::program(std::uint64_t state) const {
  compile::Compiled none;
  if (state > moves_) {
    Diagnostic d;
    d.severity = Severity::Error;
    d.code = "stock.state";
    d.message = "the stock has no state " + std::to_string(state) + ": its newest is " +
                std::to_string(moves_);
    d.effect = "Nothing was compiled.";
    none.diagnostics.push_back(std::move(d));
    return none;
  }
  const std::vector<Cut> cuts = parts(state, false);
  graph::Graph g = base_;
  std::vector<graph::NodeId> inputs = {placed(g, root_, frames_.chain(frame_))};
  for (const Cut& c : cuts) {
    graph::ResourceId id;
    id.hash = c.swept->id();
    inputs.push_back(placed(g, g.add_sweep(id), frames_.chain(c.frame)));
  }
  const graph::NodeId root =
      inputs.size() == 1 ? inputs[0] : g.add(graph::Kind::Difference, inputs, {});
  const compile::Sweeps lookup = [&](const graph::ResourceId& id) {
    for (const Cut& c : cuts) {
      if (c.swept->id() == id.hash) return c.swept;
    }
    return std::shared_ptr<const sweep::Swept>();
  };
  return compile::compile(g, root, resources_, {}, lookup);
}
```
<!-- context:end -->

## Connections
- [[dot-parts()]] - `calls` [EXTRACTED]
- [[Compiled]] - `references` [EXTRACTED]
- [[Frames]] - `references` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[Stock]] - `method` [EXTRACTED]
- [[placed()]] - `calls` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57