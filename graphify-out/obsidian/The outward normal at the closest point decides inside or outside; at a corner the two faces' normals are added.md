---
source_file: "docs/interactives/w03-face-set.html"
type: "concept"
community: "Exchange-File Records"
location: "L63"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]] · [docs/interactives/w03-face-set.html:63-80](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w03-face-set.html:63)

```html
 const nl=Math.hypot(w.n[0],w.n[1])||1,nx=w.n[0]/nl,ny=w.n[1]/nl;
 const dot=(p.x-w.q.x)*nx+(p.y-w.q.y)*ny,inside=dot<0,sd=inside?-w.d:w.d;
 document.getElementById('win').innerHTML=
  ln(p.x,p.y,w.q.x,w.q.y,'stroke="#EF9F27" stroke-width="2.5"')+
  ln(w.q.x,w.q.y,w.q.x+nx*28,w.q.y+ny*28,'stroke="#1D9E75" stroke-width="2" marker-end="url(#arrow)"')+
  `<circle cx="${w.q.x}" cy="${w.q.y}" r="4" fill="#EF9F27"/><circle cx="${p.x}" cy="${p.y}" r="5" fill="var(--text-primary)"/>`;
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

- How an imported solid answers a probe: the nearest face, the sign from its normal, boxes skipped, the face named: with [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]], [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]], [[Every answer names the STEP face that produced it]]
<!-- context:end -->

## Connections
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `semantically_similar_to` [INFERRED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `semantically_similar_to` [INFERRED]
- [[imgface-set.png]] - `references` [EXTRACTED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Exchange-File_Records