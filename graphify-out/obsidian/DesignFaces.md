---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 44"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_44
---

# DesignFaces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces` · in [[scene.h]] · [include/fieldgeom/api/scene.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:51)

```cpp
// The faces of a design, worked out the first time somebody needs them
// (fieldgeom/boundary/table.h).
class DesignFaces {
 public:
  explicit DesignFaces(std::shared_ptr<const compile::Program> design) : design_(design) {}
  const std::shared_ptr<const compile::Program>& get() const;
  // Not empty: they were needed, and could not be worked out.
  std::string failed() const;
  bool asked() const;  // somebody needed them

 private:
  std::shared_ptr<const compile::Program> design_;
  mutable std::mutex mutex_;
  mutable bool tried_ = false;
  mutable std::shared_ptr<const compile::Program> made_;
  mutable std::string why_;
};
```
<!-- context:end -->

## Connections
- [[dot-DesignFaces()]] - `method` [EXTRACTED]
- [[dot-asked()]] - `method` [EXTRACTED]
- [[dot-failed()]] - `method` [EXTRACTED]
- [[dot-get()_2]] - `method` [EXTRACTED]
- [[DesignEvaluator]] - `references` [EXTRACTED]
- [[DesignFacesasked()]] - `method` [EXTRACTED]
- [[DesignFacesfailed()]] - `method` [EXTRACTED]
- [[DesignFacesget()]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Sceneno_faces()]] - `references` [INFERRED]
- [[design__1]] - `defines` [EXTRACTED]
- [[made_]] - `defines` [EXTRACTED]
- [[main()_4]] - `references` [INFERRED]
- [[mutex_4]] - `references` [EXTRACTED]
- [[mutex__4]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[shared_ptr_24]] - `references` [EXTRACTED]
- [[string_63]] - `references` [EXTRACTED]
- [[tried__1]] - `defines` [EXTRACTED]
- [[why__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_44