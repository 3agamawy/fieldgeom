---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 40"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# with_stage()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:31)

```cpp
Profile with_stage(Profile tool, double radius, double length, SurfaceRole role) {
  Stage s;
  s.radius = Interval(radius);
  s.bottom = tool.stages.empty() ? Interval(0.0) : tool.stages.back().top;
  s.top = s.bottom + Interval(length);
  s.role = role;
  tool.stages.push_back(s);
  return tool;
}
```
<!-- context:end -->

## Connections
- [[Profile_7]] - `references` [EXTRACTED]
- [[SurfaceRole]] - `references` [EXTRACTED]
- [[The tool]] - `references` [INFERRED]
- [[profile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40