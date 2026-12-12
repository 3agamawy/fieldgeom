---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_changed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:145)

```cpp
FG_OUT void* fg_changed(void* scene, const char* names, const double* values, char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    std::vector<api::NewSize> sizes;
    for (std::string& name : lines(names)) {
      const double value = values[sizes.size()];
      sizes.push_back({std::move(name), value});
    }
    std::string reason;
    const Scene out = api::changed(**static_cast<Scene*>(scene), sizes, reason);
    if (out == nullptr) {
      said.say(reason);
      return nullptr;
    }
    return new Scene(out);
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[lines()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85