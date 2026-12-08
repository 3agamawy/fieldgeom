---
source_file: "speedtest/README.md"
type: "document"
community: "Community 276"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_276
---

# Speed test: your GPU against the GTX 1080, old method against new

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[speedtestREADME|speedtest/README.md]]
> **Speed test: your GPU against the GTX 1080, old method against new**
>
> Compares an NVIDIA GPU with the GTX 1080 that fieldgeom is developed on, each with both methods:
>
> - **Old:** the faces of a design are worked out, and bricks made of them go to the GPU.
> - **New:** the GPU runs the formula of the design itself.
>
> For Windows. Nothing has to be installed except the normal NVIDIA graphics driver. No CUDA, no
> compiler.
>
> 1. Get the files, one of these two ways:
>    - **Download:** on the GitHub page choose Code, then Download ZIP. Before you unpack it,
>      right-click the ZIP, choose Properties, tick Unblock and press OK.
>    - **Git:** `git clone -c core.longpaths=true https://github.com/3agamawy/fieldgeom.git`
> 2. Open the `speedtest` folder and double-click `RUN_SPEED_TEST.bat`.
> 3. Leave the computer alone for about five minutes. Every result is shown as four bars at the end and
>    saved in `speedtest/results`.
>
> **Watching the GPU work**
>
> While the window says **GPU ONLY**, the toolpaths are already in the GPU's memory and the processor
> only starts the next round. That takes about 40 seconds. The result says how busy the GPU was,
> according to its own driver. In the Task Manager the graph called "3D" does not show this kind of
> work: choose "Cuda" or "Compute" from the small menu above a graph, if it is there.
>
> In the other parts the processor has work too, and the GPU waits for it.
>
> **What makes it fair**
>
> The test uses 8 processor threads, as on the development computer. Then a temporary Windows power
> plan lowers the clock until two processor jobs take as long as on its i7-8700K. Your own power plan
> is put back at the end. If you close the window early, start the test again: it first puts your plan
> back. The result says how close the match was. A processor of another kind never matches exactly in
> every job.
>
> **What is measured**
>
> Ten small designs, with 1,000 simulated toolpaths of 1,024 tool places on each. `gtx1080.json` holds
> the numbers of the GTX 1080. The STEP files are only used to match the processor.
>
> The parts whose names start with a number are from SolidCraft (`tests/data/oracle/NOTICE.md`).
> `build.ps1` makes the programs in `bin` from the source.

Open in VS Code: [speedtest/README.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/README.md:1)
<!-- context:end -->

## Connections
- [[Watching the GPU work]] - `contains` [EXTRACTED]
- [[What is measured]] - `contains` [EXTRACTED]
- [[What makes it fair]] - `contains` [EXTRACTED]
- [[speedtestREADME]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_276