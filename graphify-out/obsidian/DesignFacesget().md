---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 183"
location: "L312"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# DesignFaces::get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::get` · in [[scene.cpp]] · [src/api/scene.cpp:312](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:312)

```cpp
const std::shared_ptr<const compile::Program>& DesignFaces::get() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (!tried_) {
    boundary::Table table = boundary::build(*design_, threads_, memory_.get());
    made_ = std::move(table.program);
    model_ = made_ != nullptr ? std::move(table.model) : nullptr;
    why_ = made_ != nullptr ? "" : std::move(table.why);
    tried_ = true;
  }
  return made_;
}
```
<!-- context:end -->

## Connections
- [[DesignFaces]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183