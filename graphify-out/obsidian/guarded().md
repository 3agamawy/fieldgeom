---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# guarded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:49)

```cpp
// No exception may leave a C function.
template <class Out, class Work>
Out guarded(const Text& why, Out failed, const Work& work) {
  try {
    return work();
  } catch (const std::exception& e) {
    why.say(e.what());
  } catch (...) {
    why.say("an unknown failure");
  }
  return failed;
}
```
<!-- context:end -->

## Connections
- [[Text]] - `references` [EXTRACTED]
- [[fg_changed()]] - `calls` [EXTRACTED]
- [[fg_distances()]] - `calls` [EXTRACTED]
- [[fg_engine()]] - `calls` [EXTRACTED]
- [[fg_load()]] - `calls` [EXTRACTED]
- [[fg_motions()]] - `calls` [EXTRACTED]
- [[fg_round_features()]] - `calls` [EXTRACTED]
- [[fg_scene_about()]] - `calls` [EXTRACTED]
- [[fg_simulate()]] - `calls` [EXTRACTED]
- [[fg_tool()]] - `calls` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85