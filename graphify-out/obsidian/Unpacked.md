---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 299"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# Unpacked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:50)

```cpp
// A finished result, taken apart.
struct Unpacked {
  JsonValue header;
  std::string data;
  template <typename T>
  std::vector<T> array(const char* name) const {
    const JsonValue* a = header.get("arrays")->get(name);
    if (a == nullptr) return {};
    std::vector<T> out(a->get("count")->count);
    std::memcpy(out.data(), data.data() + a->get("offset")->count, out.size() * sizeof(T));
    return out;
  }
  const JsonValue& meta(const char* name) const { return *header.get("meta")->get(name); }
};
```
<!-- context:end -->

## Connections
- [[dot-array()_1]] - `method` [EXTRACTED]
- [[dot-meta()]] - `method` [EXTRACTED]
- [[dot-result()_2]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[data_3]] - `defines` [EXTRACTED]
- [[header_3]] - `defines` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[string_84]] - `references` [EXTRACTED]
- [[unpack()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299