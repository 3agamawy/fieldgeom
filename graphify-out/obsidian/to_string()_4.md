---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:20)

```cpp
const char* to_string(JobState s) noexcept {
  switch (s) {
    case JobState::Queued:
      return "queued";
    case JobState::Running:
      return "running";
    case JobState::Succeeded:
      return "succeeded";
    case JobState::Failed:
      return "failed";
    case JobState::Cancelled:
      return "cancelled";
  }
  return "unknown";
}
```
<!-- context:end -->

## Connections
- [[dot-finish()_4]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [INFERRED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[probe()_1]] - `calls` [INFERRED]
- [[view_slices_json()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_54