---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L378"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:378](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:378)

```text
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[search()]] - `calls` [EXTRACTED]
- [[time_point_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286