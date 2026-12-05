---
source_file: "docs/interactives/w09-gpu-generations.html"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L49"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/GPU_Plan_and_Thesis_Check
---

# Jobs: a 1080p frame, inspecting 1M points, building a 256^3 brick cache; certified bounds double the work

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]] · [docs/interactives/w09-gpu-generations.html:49-52](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w09-gpu-generations.html:49)

```html
function job(){const F=facesN(),fl=30*(1+4*Math.log2(F))*(st.cert?2:1),b=st.prec/8;
 if(st.job==='frame')return {evals:2.07e6*40,fl,inB:0,outB:2.07e6*4,stay:true,label:'frame'};
 if(st.job==='insp')return {evals:1e6,fl,inB:1e6*3*b,outB:1e6*b*(st.cert?2:1),stay:false,label:'1M points'};
 return {evals:16.8e6,fl:fl*3,inB:0,outB:0,stay:true,label:'bricks'};}
```
<!-- context:end -->

## Connections
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `conceptually_related_to` [INFERRED]
- [[Step 4 GPU speed check at equal error bound]] - `conceptually_related_to` [INFERRED]
- [[interactivesw09-gpu-generations.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/GPU_Plan_and_Thesis_Check