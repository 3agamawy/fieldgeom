---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_scene_about()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:116)

```cpp
// The parameters of a design as JSON, its box, and whether it is a design. Returns the length.
FG_OUT int fg_scene_about(void* scene, double* box, char* text, int room) {
  return guarded<int>({text, room}, -1, [&] {
    const api::Scene& s = **static_cast<Scene*>(scene);
    const fg::Box3& b = s.program->bounds;
    const double all[6] = {b.lo.x, b.lo.y, b.lo.z, b.hi.x, b.hi.y, b.hi.z};
    std::copy(all, all + 6, box);
    fg::JsonWriter w;
    w.begin_object();
    w.key("design").flag(s.faces != nullptr);
    w.key("sizes").begin_object();
    for (const fg::graph::Param& p : s.graph.params()) w.key(p.name).exact(p.value);
    w.end_object();
    w.end_object();
    const std::string out = w.take();
    Text{text, room}.say(out);
    return static_cast<int>(out.size());
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85