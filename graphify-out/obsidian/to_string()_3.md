---
source_file: "src/api/engine.cpp"
type: "code"
community: "Geometry Reader"
location: "L17"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Geometry_Reader
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:17)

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
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[TEST()_21]] - `calls` [INFERRED]
- [[compare()]] - `calls` [INFERRED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Geometry_Reader