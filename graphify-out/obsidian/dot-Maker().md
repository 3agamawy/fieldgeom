---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L350"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# .Maker()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:350](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:350)

```cpp
  Maker(const Program& program, Formula& out, std::string& why)
      : program_(program), out_(out), why_(why) {
    const Box3& b = program.bounds;
    bounded_ = std::isfinite(norm(b.hi - b.lo));
    for (const Instr& in : program.tape) bounded_ = bounded_ && in.op != Op::Offset;
  }
```
<!-- context:end -->

## Connections
- [[Formula_11]] - `references` [EXTRACTED]
- [[Maker]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[make_formula()]] - `calls` [EXTRACTED]
- [[string_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342