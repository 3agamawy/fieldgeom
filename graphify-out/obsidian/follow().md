---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:47)

```text
// Windows stops a card that is busy for two seconds. How long a freeform face takes cannot be told
// beforehand, so the portions follow what the last one took.
void follow(std::size_t& portion, double seconds) {
  if (seconds < 0.05) {
    portion *= 2;
  } else if (seconds > 0.3) {
    portion = std::max<std::size_t>(portion / 4, 256);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-operator=()_4]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[size_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131