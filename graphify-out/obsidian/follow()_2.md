---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L250"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:250](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:250)

```cpp
Answer follow(const Tape& tape, const Ray& ray, double from, double guard) {
  Answer out;
  std::vector<Set> slots(tape.tape.size());
  for (std::size_t i = 0; i < tape.tape.size(); ++i) {
    const compile::Instr& in = tape.tape[i];
    switch (in.op) {
      case compile::Op::Leaf:
        slots[i] = piece_spans(tape.pieces[in.a], ray);
        break;
      case compile::Op::Min:
        slots[i] = unite(slots[in.a], slots[in.b]);
        break;
      case compile::Op::Max:
        slots[i] = intersect(slots[in.a], slots[in.b]);
        break;
      case compile::Op::Neg:
        slots[i] = complement(slots[in.a]);
        break;
      default:
        return out;
    }
  }
  const Set& s = slots.back();
  if (!s.sure) return out;
  for (int i = 0; i < s.n; ++i) {
    if (s.b[i] <= from) continue;
    if (s.a[i] <= from) return out;           // the ray starts in the material
    if (s.b[i] - s.a[i] < guard) return out;  // a sliver
    if (i > 0 && s.a[i] - s.b[i - 1] < guard && s.b[i - 1] > from - guard) return out;
    out.kind = Kind::Entry;
    out.t = s.a[i];
    return out;
  }
  out.kind = Kind::Miss;
  return out;
}
```
<!-- context:end -->

## Connections
- [[Answer_8]] - `references` [EXTRACTED]
- [[Ray_3]] - `references` [EXTRACTED]
- [[Tape]] - `references` [EXTRACTED]
- [[complement()]] - `calls` [EXTRACTED]
- [[intersect()]] - `calls` [EXTRACTED]
- [[piece_spans()]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]
- [[unite()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249