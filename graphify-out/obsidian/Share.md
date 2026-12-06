---
source_file: "src/api/engine.cpp"
type: "code"
community: "View Page Builder"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# Share

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:36)

```cpp
// One step of a job that has several: its progress is a share of the whole.
class Share final : public JobContext {
 public:
  Share(JobContext& whole, double from, double to) : whole_(whole), from_(from), to_(to) {}
  void report(std::string_view stage, double fraction) override {
    whole_.report(stage, from_ + (to_ - from_) * std::clamp(fraction, 0.0, 1.0));
  }
  bool cancelled() const override { return whole_.cancelled(); }

 private:
  JobContext& whole_;
  double from_;
  double to_;
};
```
<!-- context:end -->

## Connections
- [[dot-Share()]] - `method` [EXTRACTED]
- [[dot-cancelled()_1]] - `method` [EXTRACTED]
- [[dot-report()_1]] - `method` [EXTRACTED]
- [[JobContext]] - `inherits` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[from_]] - `defines` [EXTRACTED]
- [[to_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder