---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:108)

```cpp
  RoundFeatures read() {
    group();
    for (std::uint32_t g = 0; g < walls_.size(); ++g) borders(g);
    for (std::uint32_t g = 0; g < walls_.size(); ++g) cover(g);
    for (std::uint32_t g = 0; g < walls_.size(); ++g) ends(g);
    RoundFeatures out;
    out.list.resize(walls_.size());
    for (std::uint32_t g = 0; g < walls_.size(); ++g) out.list[g] = name(g);
    // A countersink is as good as its hole.
    for (RoundFeature& f : out.list) {
      if (f.kind != RoundKind::Countersink || f.of == kNoFeature) continue;
      if (f.state == Recognition::Recognized && out.list[f.of].state != Recognition::Recognized) {
        f.state = Recognition::Ambiguous;
        f.reason = "the hole it belongs to is not recognized";
      }
    }
    for (std::uint32_t g = 0; g < walls_.size(); ++g) side(g, out.list[g]);
    for (const RoundFeature& f : out.list) {
      out.recognized += f.state == Recognition::Recognized ? 1 : 0;
      out.ambiguous += f.state == Recognition::Ambiguous ? 1 : 0;
      out.unsupported += f.state == Recognition::Unsupported ? 1 : 0;
    }
    out.asked = asked_;
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-borders()]] - `calls` [EXTRACTED]
- [[dot-cover()]] - `calls` [EXTRACTED]
- [[dot-ends()]] - `calls` [EXTRACTED]
- [[dot-group()]] - `calls` [EXTRACTED]
- [[dot-name()_1]] - `calls` [EXTRACTED]
- [[dot-side()_1]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238