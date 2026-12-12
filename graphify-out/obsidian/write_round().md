---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# write_round()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:119)

```cpp
// The round features of an imported part, one line each.
void write_round(const api::Document& document, std::string& out) {
  const std::vector<api::RoundEntry> list = document.round_features();
  std::size_t by_state[3] = {0, 0, 0};
  for (const api::RoundEntry& e : list) ++by_state[static_cast<std::size_t>(e.feature.state)];
  out += "round features of the imported solids: " + std::to_string(list.size()) + ", " +
         std::to_string(by_state[0]) + " recognized, " + std::to_string(by_state[1]) +
         " ambiguous, " + std::to_string(by_state[2]) + " unsupported\n";
  for (const api::RoundEntry& e : list) {
    const feature::RoundFeature& f = e.feature;
    out += "  solid " + std::to_string(e.solid) + " #" + std::to_string(e.index) + " " +
           std::string(feature::round_kind_name(f.kind)) + ", " +
           std::string(feature::recognition_name(f.state)) + ": radius " + text_of(f.radius) +
           (f.radius_to != f.radius ? " to " + text_of(f.radius_to) : "") + ", from " +
           point_text(f.from) + " to " + point_text(f.to) +
           (f.kind == feature::RoundKind::Hole ? (f.through ? ", through" : ", blind") : "") + "\n";
    if (!f.reason.empty()) out += label("why") + f.reason + "\n";
  }
}
```
<!-- context:end -->

## Connections
- [[Document]] - `references` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[label()_1]] - `calls` [EXTRACTED]
- [[point_text()_1]] - `calls` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[text_of()_5]] - `calls` [EXTRACTED]
- [[write_text()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53