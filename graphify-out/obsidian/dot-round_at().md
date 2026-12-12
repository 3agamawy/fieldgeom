---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L833"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .round_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:833](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:833)

```cpp
  // The index of the round feature of this kind at (x, y) in the document's list.
  static const JsonValue* round_at(const JsonValue& document, const char* kind, double x,
                                   double y) {
    for (const JsonValue& f : document.get("features")->get("round")->get("features")->items) {
      const std::vector<JsonValue>& from = f.get("from")->items;
      if (f.get("kind")->text == kind && std::abs(from[0].number - x) < 1e-9 &&
          std::abs(from[1].number - y) < 1e-9) {
        return &f;
      }
    }
    return nullptr;
  }
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43