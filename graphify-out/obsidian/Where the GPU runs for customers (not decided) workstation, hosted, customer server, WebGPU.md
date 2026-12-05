---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L1252"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application
> **13.5 Where the GPU runs for customers (not decided)**
>
> The engine does not depend on this choice. The service protocol is the same in every option, and
> the GPU sits behind the backend interface.
>
> | Option | What the customer needs | Where their CAD files are | Cost, in outline | Main drawback |
> |---|---|---|---|---|
> | A. On the customer's workstation: the service and the browser UI on the same machine | a supported NVIDIA card and an installer | they never leave the machine | no running cost for us. The customer buys the GPU. We support many hardware and driver combinations | NVIDIA only until another backend exists |
> | B. Hosted: our servers with GPUs, the customer uses only a browser | nothing but a browser | uploaded to us, stored per customer, visible to their users and, technically, to whoever operates the servers | we pay for GPU time. Indicative on-demand prices, from third-party trackers of AWS's list in late 2026 and not from AWS itself (links in `OPEN_QUESTIONS.md`): about $0.53 per hour for an instan …
> | C. On the customer's own server: one GPU machine serving several seats on their network | a server with a GPU, installed with our help | on their network, never with us | the customer buys the server. We carry installation and support effort | slower to sell and to update than B |
> | D. In the browser itself, using the browser's GPU interface (WebGPU) | a recent browser | they never leave the machine | no running cost and no installer | a second GPU backend to build and verify. That interface offers single precision only and no control of rounding, so certified bounds need wider margins. Memory limits are tighter |
>
> What is not known: how many customers one hosted GPU can serve, because no job has been timed yet.
> P3 and P4 produce the measurements that turn the hourly prices into a cost per customer.
>
> A, B and C run the same software. D is a different backend. My suggestion is to keep all four
> possible, build nothing specific to any of them in Phase 1, and decide after GATE 1 with the
> measurements in hand. The question is in `docs/OPEN_QUESTIONS.md` with what your answer changes.
>

Open in VS Code: [docs/ARCHITECTURE.md:1252](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1252)
<!-- context:end -->

## Connections
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `semantically_similar_to` [INFERRED]
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `references` [EXTRACTED]
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - `conceptually_related_to` [INFERRED]
- [[GATE 1 stop after P6 for the review of Phase 1]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers is not decided]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items