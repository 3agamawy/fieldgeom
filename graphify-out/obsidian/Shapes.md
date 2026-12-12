---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 333"
location: "L535"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_333
---

# Shapes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:535](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:535)

```cpp
// A program as a set expression, with some of its pieces taken for nothing. Equal expressions get
// equal numbers, in whichever of the two programs they stand.
constexpr std::uint32_t kEmpty = 0;  // no point is in it
constexpr std::uint32_t kAll = 1;    // every point is in it
struct Shapes {
  struct Key {
    std::uint8_t op = 0;
    std::uint32_t a = 0;
    std::uint32_t b = 0;
    double lo = 0.0;
    double hi = 0.0;
    friend auto operator<=>(const Key&, const Key&) = default;
  };
  std::map<Key, std::uint32_t> known;
  std::uint32_t of(compile::Op op, std::uint32_t a, std::uint32_t b, const Interval& c) {
    const Key key{static_cast<std::uint8_t>(op), a, b, c.lo(), c.hi()};
    return known.try_emplace(key, static_cast<std::uint32_t>(known.size() + 2)).first->second;
  }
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
  static constexpr std::uint32_t kNoPiece = 0xffffffffU;
  static constexpr std::uint32_t kChanged = 0xfffffffeU;  // while the boxes are listed
};
```
<!-- context:end -->

## Connections
- [[dot-of()_2]] - `method` [EXTRACTED]
- [[dot-root()]] - `method` [EXTRACTED]
- [[Key]] - `contains` [EXTRACTED]
- [[kChanged]] - `defines` [EXTRACTED]
- [[kNoPiece]] - `defines` [EXTRACTED]
- [[known_5]] - `defines` [EXTRACTED]
- [[map_10]] - `references` [EXTRACTED]
- [[uint32_t_70]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_333