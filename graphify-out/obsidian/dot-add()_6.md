---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 25"
location: "L366"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:366](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:366)

```cpp
  // Puts the steps of instruction `i` on the list, its negative with `flip`. `waiting`: how many
  // values wait below it.
  bool add(std::uint32_t i, bool flip, int waiting, int level) {
    if (waiting >= f::kDepth || level > kMostLevels || out_.steps.size() > kMostSteps) {
      why_ = out_.steps.size() > kMostSteps ? "it has too many shapes" : "it is nested too deeply";
      return false;
    }
    while (program_.tape[i].op == Op::Neg) {
      i = program_.tape[i].a;
      flip = !flip;
    }
    const Instr& in = program_.tape[i];
    switch (in.op) {
      case Op::Leaf: {
        leaf(shape_of(program_.leaves[in.a]), in.a, flip, f::kLoad);
        return true;
      }
      case Op::Offset: {
        if (!add(in.a, flip, waiting, level + 1)) return false;
        f::Step s{};
        s.op = f::kOffset;
        s.upright = 1;
        s.k[0] = static_cast<float>(flip ? -in.c.mid() : in.c.mid());
        s.k[1] = static_cast<float>(in.c.rad() + 2.0 * kU * std::fabs(in.c.mid()));
        out_.steps.push_back(s);
        out_.from.push_back(0);
        return true;
      }
      case Op::Min:
      case Op::Max:
        return join(i, flip, waiting, level);
      default:
        why_ = "it has a step that is not known here";
        return false;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_6]] - `calls` [EXTRACTED]
- [[dot-join()_1]] - `calls` [EXTRACTED]
- [[dot-leaf()_2]] - `calls` [EXTRACTED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[Maker]] - `method` [EXTRACTED]
- [[shape_of()_1]] - `calls` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25