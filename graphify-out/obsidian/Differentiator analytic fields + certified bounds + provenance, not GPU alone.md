---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "GPU Plan and Thesis Check"
location: "L45"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# Differentiator: analytic fields + certified bounds + provenance, not GPU alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** GPU voxel machining simulation already exists

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - GPU voxel machining simulation already exists. Schnös et al. 2021 report about 25x (big tool) and 18x (small tool) over their sequential CPU voxel code on a roughing part, on a Tesla V100. On a laptop GPU the same case was about 1.8x, and the V100 was slower than the CPU on one small part (0.66x). Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps. Our differentiator must be analytic f …

Open in VS Code: [docs/PROJECT_BRIEF.md:45](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:45)
<!-- context:end -->

## Connections
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Frisken, Perry 2006 Designing with Distance Fields]] - `conceptually_related_to` [EXTRACTED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `conceptually_related_to` [INFERRED]
- [[Literature context, as verified against the papers (brief section 4)]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - `cites` [EXTRACTED]
- [[libfive and nTop no certified distance bound and no persistent identity found (weak evidence)]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check