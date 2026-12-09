---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# axis_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:166)

```cpp
void axis_json(JsonWriter& w, const brep::Surface& s, const ToModel& to) {
  w.key("axis").begin_object(true);
  w.key("point");
  put(w, to.point(s.frame.origin));
  w.key("direction");
  put(w, to.way(s.frame.z));
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Surface_18]] - `references` [EXTRACTED]
- [[ToModel]] - `references` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[put()_3]] - `calls` [EXTRACTED]
- [[surface_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290