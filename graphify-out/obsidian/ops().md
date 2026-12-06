---
source_file: "tests/compile_test.cpp"
type: "code"
community: "Expected Shell Data"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# ops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile_test.cpp]] · [tests/compile_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/compile_test.cpp:39)

```cpp
std::vector<Op> ops(const Program& p) {
  std::vector<Op> out;
  for (const fg::compile::Instr& i : p.tape) {
    out.push_back(i.op);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Op]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[compile_test.cpp]] - `contains` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data