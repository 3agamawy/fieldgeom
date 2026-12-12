---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# possible()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:200](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:200)

```cpp
bool possible(const compile::Program& program) {
  if (!program.bounds.is_finite() || program.tape.empty()) return false;
  for (const compile::Leaf& leaf : program.leaves) {
    switch (leaf.kind) {
      case compile::LeafKind::Plane:
      case compile::LeafKind::Sphere:
      case compile::LeafKind::Box:
      case compile::LeafKind::Cylinder:
      case compile::LeafKind::Capsule:
      case compile::LeafKind::Cone:
        break;
      default:
        return false;
    }
  }
  for (const compile::Instr& in : program.tape) {
    switch (in.op) {
      case compile::Op::Leaf:
      case compile::Op::Min:
      case compile::Op::Max:
      case compile::Op::Neg:
        break;
      default:
        return false;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249