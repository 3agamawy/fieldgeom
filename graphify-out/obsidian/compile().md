---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L428"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# compile()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:428](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:428)

```cpp
Compiled compile(const Graph& graph, NodeId root, const Resources& resources) {
  Compiled result;
  result.diagnostics = graph.validate(root);
  if (!result.diagnostics.empty()) {
    return result;
  }
  auto program = std::make_shared<Program>();
  Lowering lowering(graph, resources, *program, result.diagnostics);
  const Slot top = lowering.lower(root, Context{});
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
- [[NodeId]] - `references` [EXTRACTED]
- [[Resources_1]] - `references` [EXTRACTED]
- [[TEST()_3]] - `calls` [INFERRED]
- [[build()]] - `calls` [INFERRED]
- [[compile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity