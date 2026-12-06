---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:97)

```cpp
// Runs the tape. `leaf` gives what is known of one leaf, at a point or over a box.
template <class LeafFn>
void run(const Program& program, std::vector<Slot>& slots, LeafFn&& leaf) {
  slots.resize(program.tape.size());
  for (std::size_t i = 0; i < program.tape.size(); ++i) {
    const Instr& in = program.tape[i];
    switch (in.op) {
      case Op::Leaf:
        slots[i] = leaf(in.a);
        break;
      case Op::Min:
        slots[i] = min_of(slots[in.a], slots[in.b]);
        break;
      case Op::Max:
        slots[i] = max_of(slots[in.a], slots[in.b]);
        break;
      case Op::Neg:
        slots[i] = neg_of(slots[in.a]);
        break;
      case Op::Offset:
        slots[i] = offset_of(slots[in.a], in.c);
        break;
      case Op::MinRange:
      case Op::MaxRange:
        // Reserved: nothing emits these yet. Until then they say that nothing is known.
        slots[i] = Slot{};
        slots[i].f = Interval::entire();
        break;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[field_range()]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[neg_of()]] - `calls` [EXTRACTED]
- [[offset_of()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]
- [[witness()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers