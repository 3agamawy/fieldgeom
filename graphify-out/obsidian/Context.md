---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# Context

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context` · in [[harness.h]] · [bench/harness.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:32)

```cpp
// Handed to a benchmark body. Collects what the body reports.
class Context {
 public:
  void metric(std::string_view name, double value, std::string_view unit);
  void accuracy(double error_mm, double bound_mm);
  void no_accuracy(std::string_view reason);

  const std::vector<Metric>& metrics() const { return metrics_; }
  const std::optional<Accuracy>& reported_accuracy() const { return accuracy_; }
  const std::string& no_accuracy_reason() const { return no_accuracy_reason_; }

 private:
  std::vector<Metric> metrics_;
  std::optional<Accuracy> accuracy_;
  std::string no_accuracy_reason_;
};
```
<!-- context:end -->

## Connections
- [[dot-accuracy()]] - `method` [EXTRACTED]
- [[dot-metric()]] - `method` [EXTRACTED]
- [[dot-metrics()]] - `method` [EXTRACTED]
- [[dot-no_accuracy()]] - `method` [EXTRACTED]
- [[dot-no_accuracy_reason()]] - `method` [EXTRACTED]
- [[dot-reported_accuracy()]] - `method` [EXTRACTED]
- [[Accuracy]] - `references` [EXTRACTED]
- [[Metric]] - `references` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[optional]] - `references` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[vector_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API