---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L844"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .edit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:844](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:844)

```cpp
  std::string edit(const std::string& model, const JsonValue& feature, const std::string& what,
                   int expect = 200) {
    return post("/models/" + model + "/edit",
                "{\"solid\":" + std::to_string(feature.get("solid")->count) +
                    ",\"index\":" + std::to_string(feature.get("index")->count) + "," + what + "}",
                expect);
  }
```
<!-- context:end -->

## Connections
- [[dot-post()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43