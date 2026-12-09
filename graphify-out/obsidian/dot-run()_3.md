---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:149](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:149)

```cpp
  void run(Table& out) {
    if (design_.tape.empty()) throw Refused{"the design is empty"};
    for (std::uint32_t i = 0; i < design_.leaves.size(); ++i) take_apart(design_.leaves[i]);
    for (const compile::Instr& i : design_.tape) {
      if (i.op == Op::Offset) throw Refused{"the design has an offset"};
      if (i.op != Op::Leaf && i.op != Op::Min && i.op != Op::Max && i.op != Op::Neg) {
        throw Refused{"the design has an operation that is not known here"};
      }
    }
    if (!design_.bounds.is_finite()) throw Refused{"the shape has no end"};
    users();
    curves();
    stretches();
    merge();
    faces();
    finish(out);
  }
```
<!-- context:end -->

## Connections
- [[dot-curves()]] - `calls` [EXTRACTED]
- [[dot-faces()]] - `calls` [EXTRACTED]
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[dot-merge()]] - `calls` [EXTRACTED]
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[dot-take_apart()]] - `calls` [EXTRACTED]
- [[dot-users()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20