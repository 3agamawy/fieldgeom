---
source_file: "src/core/job.cpp"
type: "code"
community: "Community 152"
location: "L6"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# NullJobContext

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[job.cpp]] · [src/core/job.cpp:6](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/job.cpp:6)

```cpp
class NullJobContext final : public JobContext {
 public:
  void report(std::string_view, double) override {}
  bool cancelled() const override { return false; }
};
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `method` [EXTRACTED]
- [[dot-report()_5]] - `method` [EXTRACTED]
- [[JobContext]] - `inherits` [EXTRACTED]
- [[job.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152