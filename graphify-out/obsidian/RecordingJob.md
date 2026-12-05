---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L694"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# RecordingJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:694](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:694)

```cpp
class RecordingJob final : public fg::JobContext {
 public:
  explicit RecordingJob(int cancel_after) : cancel_after_(cancel_after) {}
  void report(std::string_view stage, double fraction) override {
    stages.emplace_back(stage);
    fractions.push_back(fraction);
  }
  bool cancelled() const override { return cancel_after_ >= 0 && polls_++ >= cancel_after_; }
  std::vector<std::string> stages;
  std::vector<double> fractions;

 private:
  int cancel_after_;
  mutable int polls_ = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-RecordingJob()]] - `method` [EXTRACTED]
- [[dot-cancelled()_1]] - `method` [EXTRACTED]
- [[dot-report()_1]] - `method` [EXTRACTED]
- [[JobContext]] - `inherits` [EXTRACTED]
- [[cancel_after_]] - `defines` [EXTRACTED]
- [[fractions]] - `defines` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[polls_]] - `defines` [EXTRACTED]
- [[stages]] - `defines` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers