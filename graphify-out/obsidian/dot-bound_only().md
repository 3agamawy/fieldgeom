---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 137"
location: "L396"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# .bound_only()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:396](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:396)

```cpp
  void bound_only(const Face& face, const char* why) {
    diags.add(Severity::Warning, "face_set.bound_only", face.source, 0,
              "face " + ref(face.source) + " cannot be evaluated: " + why,
              "near this face no distance is given. Away from it results are unaffected");
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `rationale_for` [INFERRED]
- [[Face]] - `references` [EXTRACTED]
- [[ref()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137