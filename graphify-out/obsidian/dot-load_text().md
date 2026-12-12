---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L789"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .load_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:789](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:789)

```cpp
  std::string load_text(const std::string& name, const std::string& text) {
    const std::string id = id_of(post("/models?name=" + name, text));
    EXPECT_EQ(ended("models", id), "succeeded") << name;
    return id;
  }
```
<!-- context:end -->

## Connections
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-id_of()]] - `calls` [EXTRACTED]
- [[dot-load_shape()]] - `calls` [EXTRACTED]
- [[dot-post()]] - `calls` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43