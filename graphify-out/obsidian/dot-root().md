---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 333"
location: "L551"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_333
---

# .root()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:551](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:551)

```cpp
  // `piece`: for each leaf of the program the number it shares with the same leaf of the other
  // program, or kNoPiece when the other has none like it.
  std::uint32_t root(const compile::Program& program, const std::vector<std::uint32_t>& piece) {
    std::vector<std::uint32_t> at(program.tape.size(), kEmpty);
    for (std::size_t i = 0; i < program.tape.size(); ++i) {
      const compile::Instr& in = program.tape[i];
      switch (in.op) {
        case compile::Op::Leaf:
          at[i] = piece[in.a] == kNoPiece ? kEmpty : of(in.op, piece[in.a], 0, Interval(0.0));
          break;
        case compile::Op::Min:  // union
          at[i] = at[in.a] == kAll || at[in.b] == kAll ? kAll
                  : at[in.a] == kEmpty                 ? at[in.b]
                  : at[in.b] == kEmpty                 ? at[in.a]
                                       : of(in.op, at[in.a], at[in.b], Interval(0.0));
          break;
        case compile::Op::Max:  // intersection
          at[i] = at[in.a] == kEmpty || at[in.b] == kEmpty ? kEmpty
                  : at[in.a] == kAll                       ? at[in.b]
                  : at[in.b] == kAll                       ? at[in.a]
                                     : of(in.op, at[in.a], at[in.b], Interval(0.0));
          break;
        case compile::Op::Neg:
          at[i] = at[in.a] == kEmpty ? kAll
                  : at[in.a] == kAll ? kEmpty
                                     : of(in.op, at[in.a], 0, Interval(0.0));
          break;
        default:  // an offset. Nothing else is written by the compiler
          at[i] = of(in.op, at[in.a], 0, in.c);
          break;
      }
    }
    return at.empty() ? kEmpty : at.back();
  }
```
<!-- context:end -->

## Connections
- [[dot-of()_2]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Shapes]] - `method` [EXTRACTED]
- [[uint32_t_70]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_333