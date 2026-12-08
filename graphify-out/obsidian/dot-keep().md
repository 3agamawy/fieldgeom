---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L534"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .keep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::keep` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:534](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:534)

```text
  // The tables, for the second look.
  void keep(const brep::brick::Tables& t) {
    const brep::brick::PartsT<double> parts{run_.put(faces_, t.faces),
                                            run_.put(curves_, t.curves),
                                            run_.put(uses_, t.uses), nullptr};
    view_.fine = run_.put(fine_, std::vector<brep::brick::Fine>{
                                     fine_of(t, parts, run_.put(face_at_, t.face_at))});
  }
```
<!-- context:end -->

## Connections
- [[dot-load()_1]] - `calls` [EXTRACTED]
- [[dot-make()]] - `calls` [EXTRACTED]
- [[dot-put()_3]] - `calls` [INFERRED]
- [[Engine]] - `method` [EXTRACTED]
- [[Tables_2]] - `references` [EXTRACTED]
- [[fine_of()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_131