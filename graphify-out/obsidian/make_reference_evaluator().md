---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 222"
location: "L392"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# make_reference_evaluator()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:392](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:392)

```cpp
std::unique_ptr<Evaluator> make_reference_evaluator(std::shared_ptr<const Program> program,
                                                    unsigned threads) {
  return std::make_unique<Reference>(std::move(program), threads);
}
```
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_26]] - `references` [EXTRACTED]
- [[unique_ptr_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222