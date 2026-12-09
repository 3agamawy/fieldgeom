---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L257"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_result_about()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:257](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:257)

```cpp
// numbers: versions, runs, solids, prepared, copied, devices. seconds: preparing, building,
// scoring.
FG_OUT void fg_result_about(void* result, std::uint64_t* numbers, double* seconds, char* device,
                            int room) {
  const api::SimulationResult& r = *static_cast<api::SimulationResult*>(result);
  const std::uint64_t all[6] = {r.versions,         r.runs,
                                r.solids,           r.prepared,
                                r.copied ? 1U : 0U, static_cast<std::uint64_t>(r.devices)};
  std::copy(all, all + 6, numbers);
  const double times[3] = {r.preparing, r.building, r.scoring};
  std::copy(times, times + 3, seconds);
  Text{device, room}.say(r.device);
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85