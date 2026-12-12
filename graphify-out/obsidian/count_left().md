---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 352"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_352
---

# count_left()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:97)

```cpp
// Why the card left an answer to the processor.
void count_left(GpuUse::LeftBy& by, const brep::brick::Answer& a) {
  namespace brick = brep::brick;
  if (a.state == brick::kCertified) {
    ++by.wide;
    return;
  }
  if (a.state == brick::kUnknown) {
    ++by.unknown;
    return;
  }
  switch (a.face) {
    case brick::kOutsideCube:
      ++by.outside;
      break;
    case brick::kNoList:
      ++by.no_list;
      break;
    case brick::kNothing:
      ++by.nothing;
      break;
    case brick::kDarkNear:
      ++by.dark;
      break;
    case brick::kBoxNear:
      ++by.box;
      break;
    case brick::kTrimUnsure:
      ++by.trim;
      break;
    case brick::kNoSide:
      ++by.side;
      break;
    case brick::kTogether:
      ++by.together;
      break;
    default:
      ++by.failed;
      break;  // kNotThere
  }
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_1]] - `calls` [EXTRACTED]
- [[Answer_11]] - `references` [EXTRACTED]
- [[LeftBy]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_352