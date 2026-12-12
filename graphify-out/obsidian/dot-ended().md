---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .ended()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:126)

```cpp
  // Waits for a model ("models") or a job ("jobs") and says how it ended.
  std::string ended(const char* list, const std::string& id) {
    for (int i = 0; i < 3000; ++i) {
      const JsonValue state = parse(get("/state"));
      bool there = false;
      for (const JsonValue& x : state.get(list)->items) {
        if (std::to_string(x.get("id")->count) != id) continue;
        there = true;
        const std::string s = x.get("state")->text;
        if (s != "queued" && s != "running") return s;
      }
      if (!there) return "gone";
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    return "still running";
  }
```
<!-- context:end -->

## Connections
- [[dot-get()_6]] - `calls` [EXTRACTED]
- [[dot-load()_2]] - `calls` [EXTRACTED]
- [[dot-load_text()]] - `calls` [EXTRACTED]
- [[dot-result()_2]] - `calls` [EXTRACTED]
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43