---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 51"
location: "L485"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# compile()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:485](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:485)

```cpp
Compiled compile(const Graph& graph, NodeId root, const Resources& resources,
                 std::span<const InstanceInfo> placements) {
  Compiled result;
  result.diagnostics = graph.validate(root);
  if (!result.diagnostics.empty()) {
    return result;
  }
  auto program = std::make_shared<Program>();
  Lowering lowering(graph, resources, *program, result.diagnostics);
  lowering.keep(placements);
  const Slot top = lowering.lower(root, Context{});
  if (!result.diagnostics.empty()) {
    return result;
  }
  check_identity(graph, *program, result.diagnostics);
  if (!result.diagnostics.empty()) {
    return result;
  }
  program->root_class = graph.classify(root);
  program->bounds = top.box;
  result.program = std::move(program);
  return result;
}
```
<!-- context:end -->

## Connections
- [[Compiled]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[TEST()_16]] - `calls` [INFERRED]
- [[build()]] - `calls` [INFERRED]
- [[check_identity()]] - `calls` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[span_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51