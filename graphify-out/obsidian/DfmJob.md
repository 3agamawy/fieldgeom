---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 167"
location: "L280"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# DfmJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:280](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:280)

```cpp
// A question about making the part (#11): fieldgeom/api/checks.h.
class DfmJob final : public Job {
 public:
  const DfmReport& report() const;  // after wait(). One without an answer says why in its note

 private:
  friend class Engine;
  struct Impl;
  explicit DfmJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-report()_1]] - `method` [EXTRACTED]
- [[DfmJobreport()]] - `method` [EXTRACTED]
- [[Enginedfm()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167