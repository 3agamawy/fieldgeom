---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# .known()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:114)

```cpp
  // Works out the faces when they are needed for the first time.
  bool known() const {
    const std::lock_guard<std::mutex> lock(mutex_);
    if (faces_ == nullptr && design_->get() != nullptr) {
      faces_ = eval::make_reference_evaluator(design_->get(), threads_);
    }
    return faces_ != nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-eval()_11]] - `calls` [EXTRACTED]
- [[dot-range()_4]] - `calls` [EXTRACTED]
- [[DesignEvaluator]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221