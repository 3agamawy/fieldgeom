---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:141)

```cpp
  std::string load(const std::string& name) {
    const std::string id = id_of(post("/models?name=" + name, step(name)));
    EXPECT_EQ(ended("models", id), "succeeded") << name;
    return id;
  }
```
<!-- context:end -->

## Connections
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-id_of()]] - `calls` [EXTRACTED]
- [[dot-post()]] - `calls` [EXTRACTED]
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[step()_1]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43