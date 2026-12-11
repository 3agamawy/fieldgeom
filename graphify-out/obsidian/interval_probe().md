---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 202"
location: "L1198"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# interval_probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1198](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1198)

```text
bool interval_probe(IntervalOp op, std::span<const Bounds<float>> a,
                    std::span<const Bounds<float>> b, std::span<Bounds<float>> out,
                    std::string& why, int device) {
  return probe<float>(op, a, b, out, why, device);
}
```
<!-- context:end -->

## Connections
- [[Bounds]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[probe()_2]] - `calls` [EXTRACTED]
- [[span_34]] - `references` [EXTRACTED]
- [[string_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202