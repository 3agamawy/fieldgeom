---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Edge Tessellation"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# finding()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:55)

```cpp
// What the samples of one named face showed, in words.
std::string finding(const feature::FaceCheck& c) {
  if (!c.resolved) return "not looked at";
  if (!c.checked) return "could not be looked at";
  const std::string points = " of " + std::to_string(c.samples) + " points";
  switch (c.expect) {
    case graph::Expect::Ring:
      if (c.sectors_shown == 0) return "shows nowhere";
      return (c.sectors_shown == c.sectors ? "all the way round (" : "open (shows on ") +
             std::to_string(c.sectors_shown) + " of " + std::to_string(c.sectors) + " sectors)";
    case graph::Expect::Some:
      if (c.shown != 0) return "shows (" + std::to_string(c.shown) + points + ")";
      if (c.covered != 0)
        return "lies where another face lies (" + std::to_string(c.covered) + points + ")";
      return "shows nowhere";
    case graph::Expect::None:
      return (c.shown + c.covered == 0 ? "an opening (" : "closed (") +
             std::to_string(c.shown + c.covered) + points + " on the part)";
  }
  return "";
}
```
<!-- context:end -->

## Connections
- [[FaceCheck]] - `references` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation