---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 238"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .Builder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:25)

```cpp
  Builder(Scene& scene, JobContext& job, const brep::FaceSetOptions& options)
      : s_(scene), job_(job), options_(options) {}
```
<!-- context:end -->

## Connections
- [[Builder_4]] - `method` [EXTRACTED]
- [[FaceSetOptions]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Scene_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238