---
source_file: "docs/interactives/w04-bvh.html"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L38"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# A box farther away than the closest face found so far is skipped, and the answer equals measuring every face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Nothing that could win is ever dropped

From [[interactivesw04-bvh.html|docs/interactives/w04-bvh.html]] · [docs/interactives/w04-bvh.html:38-40](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w04-bvh.html:38)

```html
 const visit=n=>{if(boxD(p,n.bb)>best.d)return;opened.add(n.id);
  if(n.faces){n.faces.forEach(f=>{measured.add(f.id);const r=segD(p,f);if(r.d<best.d)best={d:r.d,q:r.q,f};});return;}
  const k=n.kids.slice().sort((u,v)=>boxD(p,u.bb)-boxD(p,v.bb));k.forEach(visit);};
```

Groups it belongs to:

- How an imported solid answers a probe: the nearest face, the sign from its normal, boxes skipped, the face named: with [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]], [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]], [[Every answer names the STEP face that produced it]]
<!-- context:end -->

## Connections
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - `semantically_similar_to` [INFERRED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `conceptually_related_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `semantically_similar_to` [INFERRED]
- [[imgbvh.png]] - `references` [EXTRACTED]
- [[interactivesw04-bvh.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping