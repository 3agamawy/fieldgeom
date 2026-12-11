---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# witness()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:183](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:183)

```cpp
// Is the surface point in `q` (a point of the winning leaf's surface) on the surface of the whole
// shape? Yes when, on the way from that leaf up to the root, every other operand of a union is
// certainly outside at q and every other operand of an intersection certainly inside: then near q
// the whole shape and the leaf are the same. A tie, as where two parts touch, fails.
bool witness(const Program& program, Scratch& scratch, const IVec3& q, bool unions) {
  run(program, scratch.over_box, [&](std::uint32_t leaf) {
    // Of a union only whether the others are outside counts.
    if (const double away = unions ? away_from(program, program.leaves[leaf], q) : 0.0;
        away > 0.0) {
      return farther(leaf, away);
    }
    const compile::LeafRange r = compile::leaf_range(program, leaf, q);
    Slot s;
    s.f = r.value;
    s.lower_ok = r.lower_ok;
    s.upper_ok = r.upper_ok;
    s.winner = leaf;
    return s;
  });
  std::size_t i = program.tape.size() - 1;
  for (;;) {
    const Instr& in = program.tape[i];
    const bool took_b = scratch.at_point[i].took_b;
    switch (in.op) {
      case Op::Leaf:
        return true;
      case Op::Neg:
        i = in.a;
        break;
      case Op::Min: {
        const Slot& other = scratch.over_box[took_b ? in.a : in.b];
        if (!(other.lower_ok && other.f.lo() > 0.0)) {
          return false;
        }
        i = took_b ? in.b : in.a;
        break;
      }
      case Op::Max: {
        const Slot& other = scratch.over_box[took_b ? in.a : in.b];
        if (!(other.upper_ok && other.f.hi() < 0.0)) {
          return false;
        }
        i = took_b ? in.b : in.a;
        break;
      }
      case Op::Offset:
      case Op::MinRange:
      case Op::MaxRange:
        return false;  // an offset moves the surface away from the leaf's
    }
  }
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Scratch]] - `references` [EXTRACTED]
- [[away_from()]] - `calls` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[farther()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51