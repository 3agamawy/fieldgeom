---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# ended_well()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:72)

```cpp
bool ended_well(api::Job& job, const Text& why) {
  const api::JobState state = job.wait();
  if (state == api::JobState::Succeeded) return true;
  why.say(state == api::JobState::Failed ? job.failure() : "cancelled");
  return false;
}
```
<!-- context:end -->

## Connections
- [[Job]] - `references` [EXTRACTED]
- [[Text]] - `references` [EXTRACTED]
- [[fg_distances()]] - `calls` [EXTRACTED]
- [[fg_load()]] - `calls` [EXTRACTED]
- [[fg_simulate()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85