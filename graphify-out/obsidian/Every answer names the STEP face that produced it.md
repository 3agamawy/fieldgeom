---
source_file: "docs/interactives/w03-face-set.html"
type: "concept"
community: "Assembly Representation Mapping"
location: "L69"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Every answer names the STEP face that produced it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]] · [docs/interactives/w03-face-set.html:69-80](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w03-face-set.html:69)

```html
 document.getElementById('tb').innerHTML=res.map(r=>`<tr class="${r===w?'win':''}"><td>${r.id}</td><td>${r.t}</td><td>${r.d.toFixed(1)}</td></tr>`).join('');
 document.getElementById('res').innerHTML=
  `<b>Smallest: ${w.id} at ${w.d.toFixed(1)} mm</b>${w.corner?' (closest point is a corner, so the normal is the sum of both faces\' normals)':''}<br>`+
  `Normal points ${inside?'away from':'toward'} the probe, so the probe is <b>${inside?'inside':'outside'}</b><br>`+
  `<b>f(p) = ${sd>0?'+':''}${sd.toFixed(1)} mm</b>, from face ${w.id}`;
}
const s=document.getElementById('s');
function mv(e){const b=s.getBoundingClientRect();upd({x:(e.clientX-b.left)/b.width*400,y:(e.clientY-b.top)/b.height*280});}
s.addEventListener('pointermove',mv);s.addEventListener('pointerdown',mv);
upd({x:150,y:95});
</script>
</body></html>
```

Groups it belongs to:

- How an imported solid answers a probe: the nearest face, the sign from its normal, boxes skipped, the face named: with [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]], [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]], [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]]
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [INFERRED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping