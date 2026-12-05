---
source_file: "src/io/importer.cpp"
type: "code"
community: "Library Sources and Version"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# importer.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/io/importer.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/importer.cpp) · 68 lines

Recent commits:

- 2026-12-03 · `db82070` · P1 (in progress): STEP reader, B-rep checks and importer interface

> [!abstract]- Full source (68 lines)
> ```cpp
> #include "fieldgeom/io/importer.h"
>
> namespace fg::io {
>
> const char* to_string(Treatment t) noexcept {
>   switch (t) {
>     case Treatment::Read:
>       return "read";
>     case Treatment::Ignored:
>       return "ignored";
>     case Treatment::Deferred:
>       return "deferred";
>     case Treatment::Unsupported:
>       return "unsupported";
>     case Treatment::Unknown:
>       return "unknown";
>   }
>   return "unknown";
> }
>
> bool visit(const Assembly& assembly, std::uint64_t max_nodes,
>            const std::function<void(const Placed&)>& fn) {
>   struct Level {
>     std::uint32_t component;
>     std::size_t next;
>   };
>   const auto& components = assembly.components;
>   std::uint64_t visited = 0;
>   Placed node;
>   std::vector<Transform> to_root;
>   std::vector<Level> stack;
>   auto emit = [&](std::uint32_t component) {
>     if (visited >= max_nodes) return false;
>     ++visited;
>     node.component = component;
>     node.to_root = to_root.back();
>     fn(node);
>     return true;
>   };
>   for (std::uint32_t root : assembly.roots) {
>     if (root >= components.size()) continue;
>     node.path.clear();
>     to_root.assign(1, Transform{});
>     stack.assign(1, Level{root, 0});
>     if (!emit(root)) return false;
>     while (!stack.empty()) {
>       Level& top = stack.back();
>       const Component& c = components[top.component];
>       if (top.next >= c.children.size()) {
>         stack.pop_back();
>         to_root.pop_back();
>         if (!node.path.empty()) node.path.pop_back();
>         continue;
>       }
>       const Occurrence& occ = c.children[top.next++];
>       if (occ.component >= components.size()) continue;
>       // An importer hands over a graph without cycles. Should one slip through, stop here.
>       if (stack.size() > components.size()) return false;
>       to_root.push_back(compose(to_root.back(), occ.to_parent));
>       node.path.push_back(&occ);
>       if (!emit(occ.component)) return false;
>       stack.push_back(Level{occ.component, 0});
>     }
>   }
>   return true;
> }
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[to_string()]] - `contains` [EXTRACTED]
- [[visit()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version