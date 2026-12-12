---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 4"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# problem_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:41)

```cpp
std::string problem_of(const Profile& tool) {
  if (tool.stages.empty()) {
    return "the tool has no stage";
  }
  for (std::size_t i = 0; i < tool.stages.size(); ++i) {
    const Stage& s = tool.stages[i];
    const std::string who = "stage " + std::to_string(i) + " of the tool";
    if (!finite(s.radius) || !finite(s.corner) || !finite(s.bottom) || !finite(s.top) ||
        !s.radius.is_valid() || !s.corner.is_valid() || !s.bottom.is_valid() || !s.top.is_valid()) {
      return who + ": one of its numbers is not a finite range";
    }
    if (!(s.radius.lo() > 0.0)) {
      return who + ": the radius must be greater than 0";
    }
    if (s.corner.lo() < 0.0 || s.corner.hi() > s.radius.lo()) {
      return who + ": the corner radius must be between 0 and the radius";
    }
    // The straight flank must reach the top, or the rim of the top is not where the distance
    // above the stage takes it to be.
    if (!(s.top.lo() >= (s.bottom + s.corner).hi())) {
      return who + ": the top must be at or above the bottom plus the corner radius";
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-is_valid()_1]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Profile_7]] - `references` [EXTRACTED]
- [[Sweptmake()]] - `calls` [INFERRED]
- [[finite()_2]] - `calls` [EXTRACTED]
- [[profile.cpp]] - `contains` [EXTRACTED]
- [[string_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4