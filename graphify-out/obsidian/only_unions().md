---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# only_unions()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:139](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:139)

```cpp
// Nothing but a union: of such a program, as of an assembly, a leaf that is certainly farther than
// another one need not be asked.
bool only_unions(const Program& program) {
  return std::all_of(program.tape.begin(), program.tape.end(),
                     [](const Instr& i) { return i.op == Op::Leaf || i.op == Op::Min; });
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51