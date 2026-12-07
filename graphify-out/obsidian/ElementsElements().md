---
source_file: "src/mesh/elements.cpp"
type: "code"
community: "Community 103"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# Elements::Elements()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements::Elements` · in [[elements.cpp]] · [src/mesh/elements.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.cpp:22)

```cpp
Elements::Elements(const compile::Program& program) : program_(program) {
  // From the root down: which level of every leaf's own distance ends up on the surface. An
  // offset by c moves the surface to where the shape below it has the distance c.
  struct Todo {
    std::uint32_t instr;
    double level;
    bool flipped;
  };
  if (program.tape.empty()) return;
  std::vector<Todo> todo{{static_cast<std::uint32_t>(program.tape.size() - 1), 0.0, false}};
  while (!todo.empty()) {
    const Todo t = todo.back();
    todo.pop_back();
    const compile::Instr& in = program.tape[t.instr];
    switch (in.op) {
      case compile::Op::Leaf:
        add_leaf(program.leaves[in.a], in.a, t.level, t.flipped);
        break;
      case compile::Op::Min:
      case compile::Op::Max:
        todo.push_back({in.b, t.level, t.flipped});
        todo.push_back({in.a, t.level, t.flipped});
        break;
      case compile::Op::Neg:
        todo.push_back({in.a, -t.level, !t.flipped});
        break;
      case compile::Op::Offset:
        todo.push_back({in.a, t.level + in.c.mid(), t.flipped});
        break;
      case compile::Op::MinRange:
      case compile::Op::MaxRange:
        break;  // reserved: nothing emits these
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-add_leaf()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[elements.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103