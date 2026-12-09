---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 329"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# DesignFaces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces` · in [[scene.h]] · [include/fieldgeom/api/scene.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:56)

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
  mutable std::string why_;
};
```
<!-- context:end -->

## Connections
- [[dot-asked()]] - `method` [EXTRACTED]
- [[dot-failed()]] - `method` [EXTRACTED]
- [[dot-get()_2]] - `method` [EXTRACTED]
- [[dot-memory()_1]] - `method` [EXTRACTED]
- [[dot-place()]] - `references` [INFERRED]
- [[dot-threads()]] - `method` [EXTRACTED]
- [[dot-whole()]] - `method` [EXTRACTED]
- [[DesignEvaluator]] - `references` [EXTRACTED]
- [[DesignFacesasked()]] - `method` [EXTRACTED]
- [[DesignFacesfailed()]] - `method` [EXTRACTED]
- [[DesignFacesget()]] - `method` [EXTRACTED]
- [[DesignFaceswhole()]] - `method` [EXTRACTED]
- [[Memory_1]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Sceneno_faces()]] - `references` [INFERRED]
- [[design__1]] - `defines` [EXTRACTED]
- [[made_]] - `defines` [EXTRACTED]
- [[main()_3]] - `references` [INFERRED]
- [[mutex_7]] - `references` [EXTRACTED]
- [[mutex__6]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[shared_ptr_28]] - `references` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]
- [[tried__1]] - `defines` [EXTRACTED]
- [[why__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_329