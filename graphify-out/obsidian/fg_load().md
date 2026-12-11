---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:93)

```cpp
FG_OUT void* fg_load(void* engine, const char* name, const char* bytes, std::uint64_t size,
                     char* why, int room) {
  const Text said{why, room};
  return guarded<void*>(said, nullptr, [&]() -> void* {
    const auto job = static_cast<api::Engine*>(engine)->load(std::make_unique<fg::io::MemorySource>(
        name, std::string(bytes, static_cast<std::size_t>(size))));
    if (!ended_well(*job, said)) return nullptr;
    const Scene scene = job->scene();
    if (scene == nullptr || scene->program == nullptr) {
      std::string all = "there is nothing in it to evaluate";
      for (const auto* list : {&scene->import.diagnostics, &scene->diagnostics}) {
        for (const fg::Diagnostic& d : list->items()) all += "; " + d.message;
      }
      said.say(all);
      return nullptr;
    }
    return new Scene(scene);
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[ended_well()]] - `calls` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85