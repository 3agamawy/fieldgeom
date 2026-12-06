---
source_file: "docs/interactives/w02-plate-2d.html"
type: "concept"
community: "Exchange-File Records"
location: "L96"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Exchange-File_Records
---

# Hover probe: the distance, which leaf decided it, and a circle of that radius that holds no surface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw02-plate-2d.html|docs/interactives/w02-plate-2d.html]] · [docs/interactives/w02-plate-2d.html:96-104](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w02-plate-2d.html:96)

```html
function drawProbe(cx,r){
 ctx.putImageData(img,0,0);
 const s=sd(probe.x,probe.y,cx,r),R=Math.abs(s.d)*2;
 ctx.strokeStyle='#EF9F27';ctx.lineWidth=2;ctx.setLineDash([6,5]);
 ctx.beginPath();ctx.arc(probe.x*2,probe.y*2,R,0,7);ctx.stroke();ctx.setLineDash([]);
 ctx.fillStyle='#EF9F27';ctx.beginPath();ctx.arc(probe.x*2,probe.y*2,6,0,7);ctx.fill();
 const side=s.d<0?'inside':'outside';
 document.getElementById('fread').innerHTML=`<b>f(p) = max( box(p), &minus;hole(p) )</b><br>Probe: d = ${s.d.toFixed(1)} mm (${side}), decided by the ${s.win} leaf. The dashed circle is empty of surface.`;
}
```
<!-- context:end -->

## Connections
- [[A 3D probe sphere of radius d touches the part exactly at the closest point]] - `semantically_similar_to` [INFERRED]
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - `conceptually_related_to` [INFERRED]
- [[interactivesw02-plate-2d.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Exchange-File_Records