---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L289"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:289](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:289)

```cpp
Detail evaluate(const Program& program, const Vec3& p, const EvalOptions& options) {
  Scratch scratch;
  return evaluate_with(program, p, options, true, scratch);
}
```
<!-- context:end -->

## Connections
- [[Detail]] - `references` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers