---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_engine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:84)

```cpp
FG_OUT void* fg_engine(unsigned threads, int gpu, char* why, int room) {
  return guarded<void*>({why, room}, nullptr, [&]() -> void* {
    api::EngineConfig config;
    config.threads = std::max(1U, threads);
    config.gpu = gpu != 0;
    return api::Engine::create(config).release();
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85