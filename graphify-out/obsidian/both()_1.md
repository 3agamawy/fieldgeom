---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Parameter Value Kinds"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parameter_Value_Kinds
---

# both()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:72)

```cpp
Pair both(const Solid& s, const Wrap& wrap) {
  Pair out;
  Graph g;
  out.leaf = g.add_face_set(ResourceId{s.set->info().id}, true, s.file);
  const Compiled a = fg::compile::compile(g, wrap(g, out.leaf), only(s.set));
  for (const fg::Diagnostic& d : a.diagnostics) {
    ADD_FAILURE() << s.file << ": " << d.code << ": " << d.message;
  }
  out.solid = a.program;
  Twin t = twin_of(s.file);
  const Compiled b = fg::compile::compile(t.g, wrap(t.g, t.root));
  EXPECT_TRUE(b.diagnostics.empty()) << s.file;
  out.twin = b.program;
  return out;
}
```
<!-- context:end -->

## Connections
- [[Pair]] - `references` [EXTRACTED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[Wrap]] - `references` [EXTRACTED]
- [[only()]] - `calls` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[twin_of()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Parameter_Value_Kinds