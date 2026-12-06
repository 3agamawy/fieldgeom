---
source_file: "docs/interactives/w03-face-set.html"
type: "concept"
community: "Product Readiness and Identity"
location: "L55"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]] · [docs/interactives/w03-face-set.html:55-74](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w03-face-set.html:55)

```html
function upd(p){
 const res=[];
 segs.forEach((s,i)=>{const r=segQ(p,s);const d=Math.hypot(p.x-r.q.x,p.y-r.q.y);const n=r.end?adjN(i,r.end):s.n;res.push({id:s.id,t:s.t,q:r.q,d,n,corner:!!r.end});});
 const vx=p.x-C.x,vy=p.y-C.y,L=Math.hypot(vx,vy)||1e-9;const qc={x:C.x+R*vx/L,y:C.y+R*vy/L};
 res.push({id:'F5',t:'cylinder',q:qc,d:Math.abs(L-R),n:[-vx/L,-vy/L],corner:false});
 let w=res.reduce((a,b)=>b.d<a.d?b:a);
 let c='';res.forEach(r=>{if(r!==w)c+=ln(p.x,p.y,r.q.x,r.q.y,'stroke="var(--text-muted)" stroke-width="1" stroke-dasharray="4 4" opacity=".7"')+`<circle cx="${r.q.x}" cy="${r.q.y}" r="2.5" fill="var(--text-muted)"/>`;});
 document.getElementById('cand').innerHTML=c;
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
```

Groups it belongs to:

- How an imported solid answers a probe: the nearest face, the sign from its normal, boxes skipped, the face named: with [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]], [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]], [[Every answer names the STEP face that produced it]]
<!-- context:end -->

## Connections
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [INFERRED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Product_Readiness_and_Identity