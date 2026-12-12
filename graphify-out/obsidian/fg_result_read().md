---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L283"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_result_read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:283](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:283)

```cpp
// Six floats (clearance, bound, at_least, the way out), six whole numbers (pose, ball, what, face,
// cut in, unsure) and the node of the face, for each score.
FG_OUT void fg_result_read(void* result, float* floats, std::uint32_t* counts,
                           std::uint64_t* nodes) {
  for (const api::MotionScore& m : static_cast<api::SimulationResult*>(result)->scores) {
    const brick::Score& s = m.score;
    for (const float v : {s.clearance, s.bound, s.at_least, s.gx, s.gy, s.gz}) *floats++ = v;
    for (const std::uint32_t v : {s.pose, s.ball, m.what, m.patch.face(), s.gouging, s.unsure}) {
      *counts++ = v;
    }
    *nodes++ = m.patch.node();
  }
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_108]] - `references` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85