---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L217"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:217](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:217)

```cpp
  // What the formula says: is p material?
  bool inside(const Vec3& p) {
    truth_.resize(design_.tape.size());
    for (std::size_t i = 0; i < design_.tape.size(); ++i) {
      const compile::Instr& in = design_.tape[i];
      switch (in.op) {
        case Op::Leaf:
          truth_[i] = in_piece(pieces_[in.a], p) ? 1 : 0;
          break;
        case Op::Min:
          truth_[i] = truth_[in.a] | truth_[in.b];
          break;
        case Op::Max:
          truth_[i] = truth_[in.a] & truth_[in.b];
          break;
        default:
          truth_[i] = 1 - truth_[in.a];
          break;
      }
    }
    return truth_.back() != 0;
  }
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [EXTRACTED]
- [[dot-hold_against_the_formula()]] - `calls` [EXTRACTED]
- [[dot-in_piece()]] - `calls` [EXTRACTED]
- [[dot-stretch()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20