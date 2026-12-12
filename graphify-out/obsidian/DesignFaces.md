---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 183"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# DesignFaces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces` · in [[scene.h]] · [include/fieldgeom/api/scene.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:59)

```cpp
// The faces of a design, worked out the first time somebody needs them
// (fieldgeom/boundary/table.h).
class DesignFaces {
 public:
  // `memory`: of another version of the same design. The faces do not depend on it, or on the
  // threads.
  explicit DesignFaces(std::shared_ptr<const compile::Program> design, unsigned threads = 1,
                       std::shared_ptr<boundary::Memory> memory = nullptr);
  const std::shared_ptr<const compile::Program>& get() const;
  // The same faces with their edges and corners, for whoever describes one of them. Face number f
  // of it is face number f of the solid in get(), which says where each came from (Leaf::from).
  // Null: there are none.
  std::shared_ptr<const brep::Model> model() const;
  // False: there are none, or one of them cannot be evaluated. Near that one nothing is certain.
  bool whole() const;
  // Not empty: they were needed, and could not be worked out.
  std::string failed() const;
  bool asked() const;  // somebody needed them
  unsigned threads() const { return threads_; }
  const std::shared_ptr<boundary::Memory>& memory() const { return memory_; }

 private:
  std::shared_ptr<const compile::Program> design_;
  unsigned threads_;
  std::shared_ptr<boundary::Memory> memory_;
  mutable std::mutex mutex_;
  mutable bool tried_ = false;
  mutable std::shared_ptr<const compile::Program> made_;
  mutable std::shared_ptr<const brep::Model> model_;
  mutable std::string why_;
};
```
<!-- context:end -->

## Connections
- [[dot-asked()]] - `method` [EXTRACTED]
- [[dot-failed()]] - `method` [EXTRACTED]
- [[dot-get()_2]] - `method` [EXTRACTED]
- [[dot-memory()_2]] - `method` [EXTRACTED]
- [[dot-model()]] - `method` [EXTRACTED]
- [[dot-threads()]] - `method` [EXTRACTED]
- [[dot-whole()]] - `method` [EXTRACTED]
- [[DesignEvaluator]] - `references` [EXTRACTED]
- [[DesignFacesasked()]] - `method` [EXTRACTED]
- [[DesignFacesfailed()]] - `method` [EXTRACTED]
- [[DesignFacesget()]] - `method` [EXTRACTED]
- [[DesignFacesmodel()]] - `method` [EXTRACTED]
- [[DesignFaceswhole()]] - `method` [EXTRACTED]
- [[Memory_1]] - `references` [EXTRACTED]
- [[Model_20]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Sceneno_faces()]] - `references` [INFERRED]
- [[design_]] - `defines` [EXTRACTED]
- [[design_face_json()]] - `references` [INFERRED]
- [[made_]] - `defines` [EXTRACTED]
- [[main()_5]] - `references` [INFERRED]
- [[mutex_4]] - `references` [EXTRACTED]
- [[mutex__5]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[shared_ptr_19]] - `references` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]
- [[tried__1]] - `defines` [EXTRACTED]
- [[why__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183