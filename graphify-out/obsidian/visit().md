---
source_file: "src/io/importer.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# visit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.cpp]] · [src/io/importer.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/importer.cpp:21)

```cpp
bool visit(const Assembly& assembly, std::uint64_t max_nodes,
           const std::function<void(const Placed&)>& fn) {
  struct Level {
    std::uint32_t component;
    std::size_t next;
  };
  const auto& components = assembly.components;
  std::uint64_t visited = 0;
  Placed node;
  std::vector<Transform> to_root;
  std::vector<Level> stack;
  auto emit = [&](std::uint32_t component) {
    if (visited >= max_nodes) return false;
    ++visited;
    node.component = component;
    node.to_root = to_root.back();
    fn(node);
    return true;
  };
  for (std::uint32_t root : assembly.roots) {
    if (root >= components.size()) continue;
    node.path.clear();
    to_root.assign(1, Transform{});
    stack.assign(1, Level{root, 0});
    if (!emit(root)) return false;
    while (!stack.empty()) {
      Level& top = stack.back();
      const Component& c = components[top.component];
      if (top.next >= c.children.size()) {
        stack.pop_back();
        to_root.pop_back();
        if (!node.path.empty()) node.path.pop_back();
        continue;
      }
      const Occurrence& occ = c.children[top.next++];
      if (occ.component >= components.size()) continue;
      // An importer hands over a graph without cycles. Should one slip through, stop here.
      if (stack.size() > components.size()) return false;
      to_root.push_back(compose(to_root.back(), occ.to_parent));
      node.path.push_back(&occ);
      if (!emit(occ.component)) return false;
      stack.push_back(Level{occ.component, 0});
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Assembly]] - `references` [EXTRACTED]
- [[compose()_1]] - `calls` [INFERRED]
- [[function_3]] - `references` [EXTRACTED]
- [[importer.cpp]] - `contains` [EXTRACTED]
- [[measure()]] - `calls` [INFERRED]
- [[report_text()]] - `calls` [INFERRED]
- [[uint64_t_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer