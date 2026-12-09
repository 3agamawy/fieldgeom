---
source_file: "tests/eval_test.cpp"
type: "code"
community: "Community 219"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[eval_test.cpp]] · [tests/eval_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:41)

```cpp
std::shared_ptr<const Program> build(const Graph& g, NodeId root) {
  const Compiled c = compile(g, root);
  EXPECT_NE(c.program, nullptr);
  for (const fg::Diagnostic& d : c.diagnostics) {
    ADD_FAILURE() << d.code << ": " << d.message;
  }
  return c.program;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_22]] - `calls` [EXTRACTED]
- [[compile()]] - `calls` [INFERRED]
- [[eval_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219