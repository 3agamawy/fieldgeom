---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# text_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:110)

```cpp
std::string text_of(const fg::feature::Status& s) {
  return std::string(fg::feature::state_name(s.state)) + ": " + s.what + " [" + s.where + "] " +
         s.remedy;
}
```
<!-- context:end -->

## Connections
- [[Status_6]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds