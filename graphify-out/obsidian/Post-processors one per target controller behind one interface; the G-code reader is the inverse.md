---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 144"
location: "L1382"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_144
---

# Post-processors: one per target controller behind one interface; the G-code reader is the inverse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.5 Where the GPU runs for customers (not decided)
> | Option | What the customer needs | Where their CAD files are | Cost, in outline | Main drawback |
> |---|---|---|---|---|
> | A. On the customer's workstation: the service and the browser UI on the same machine | a supported NVIDIA card and an installer | they never leave the machine | no running cost for us. The customer buys the GPU. We support many hardware and driver combinations | NVIDIA only until another backend exists |
> | B. Hosted: our servers with GPUs, the customer uses only a browser | nothing but a browser | uploaded to us, stored per customer, visible to their users and, technically, to whoever operates the servers | we pay for GPU time. Indicative on-demand prices, from third-party trackers of AWS's list in late 2026 and not from AWS itself (links in `OPEN_QUESTIONS.md`): about $0.53 per hour for an instan …
> | C. On the customer's own server: one GPU machine serving several seats on their network | a server with a GPU, installed with our help | on their network, never with us | the customer buys the server. We carry installation and support effort | slower to sell and to update than B |
> | D. In the browser itself, using the browser's GPU interface (WebGPU) | a recent browser | they never leave the machine | no running cost and no installer | a second GPU backend to build and verify. That interface offers single precision only and no control of rounding, so certified bounds need wider margins. Memory limits are tighter |

Open in VS Code: [docs/ARCHITECTURE.md:1382](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1382)
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q3 output, post-processors and G-code for our own controllers]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_144