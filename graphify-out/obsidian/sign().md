---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# sign()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:65)

```cpp
int sign(double x) { return (x > 0.0) - (x < 0.0); }
```
<!-- context:end -->

## Connections
- [[exact_product()]] - `calls` [EXTRACTED]
- [[exact_quotient()]] - `calls` [EXTRACTED]
- [[exact_sqrt()]] - `calls` [EXTRACTED]
- [[exact_sum()]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity