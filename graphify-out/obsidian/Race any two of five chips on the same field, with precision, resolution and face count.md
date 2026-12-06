---
source_file: "docs/interactives/w10-two-chip-race.html"
type: "concept"
community: "Explainer Pages"
location: "L40"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# Race any two of five chips on the same field, with precision, resolution and face count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw10-two-chip-race.html|docs/interactives/w10-two-chip-race.html]] · [docs/interactives/w10-two-chip-race.html:40-45](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w10-two-chip-race.html:40)

```html
const DEV={
 cpu:{n:'CPU, i7-8700K',cpu:1,cores:6,w:{32:8,64:4},32:0.82e12,64:0.41e12,note:'2017 desktop CPU'},
 g1080:{n:'GPU, GTX 1080',lanes:2560,32:8.9e12,64:0.28e12,launch:10e-6,pcie:12e9,note:'2016 · the machine in the brief'},
 g9070:{n:'GPU, RX 9070 XT',lanes:4096,32:48.7e12,64:1.52e12,launch:8e-6,pcie:50e9,note:'2025 · stand-in for the unreleased 9080 · HIP, not CUDA'},
 g5090:{n:'GPU, RTX 5090',lanes:21760,32:104.8e12,64:1.64e12,launch:5e-6,pcie:50e9,note:'2025 · CUDA'},
 h200:{n:'GPU, H200 SXM',lanes:16896,32:67e12,64:34e12,launch:5e-6,pcie:50e9,note:'2024 data centre · no display out'}};
```
<!-- context:end -->

## Connections
- [[Five devices compared i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency]] - `references` [INFERRED]
- [[Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs]] - `semantically_similar_to` [INFERRED]
- [[interactivesw10-two-chip-race.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Explainer_Pages