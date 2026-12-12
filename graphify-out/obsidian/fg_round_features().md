---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_round_features()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:137](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:137)

```cpp
// The round features recognised on the solids of an imported part (step #23): the engine's own
// list, as api::Document gives it and `fg features --json` prints it. Returns the length.
FG_OUT int fg_round_features(void* scene, char* text, int room) {
  return guarded<int>({text, room}, -1, [&] {
    const std::string out = api::Document::open(*static_cast<Scene*>(scene))->round_features_json();
    Text{text, room}.say(out);
    return static_cast<int>(out.size());
  });
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[guarded()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85