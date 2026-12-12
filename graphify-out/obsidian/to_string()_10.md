---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:21)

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
- [[SurfacePath_2]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[surface_path()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54