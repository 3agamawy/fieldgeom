---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 356"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_356
---

# .array()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:54)

```cpp
  template <typename T>
  std::vector<T> array(const char* name) const {
    const JsonValue* a = header.get("arrays")->get(name);
    if (a == nullptr) return {};
    std::vector<T> out(a->get("count")->count);
    std::memcpy(out.data(), data.data() + a->get("offset")->count, out.size() * sizeof(T));
    return out;
  }
```
<!-- context:end -->

## Connections
- [[Unpacked]] - `method` [EXTRACTED]
- [[data_3]] - `calls` [EXTRACTED]
- [[vector_88]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_356