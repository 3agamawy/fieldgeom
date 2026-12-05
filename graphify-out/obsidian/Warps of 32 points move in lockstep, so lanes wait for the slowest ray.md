---
source_file: "docs/interactives/w06-cpu-gpu-fields.html"
type: "concept"
community: "Explainer Pages"
location: "L83"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Warps of 32 points move in lockstep, so lanes wait for the slowest ray

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]] · [docs/interactives/w06-cpu-gpu-fields.html:83-97](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w06-cpu-gpu-fields.html:83)

```html
 document.getElementById('gt').innerHTML=`<b>${gd?'Done in '+fmt(S.G.T):gl?'Launching and copying… '+fmt(now):'Working… '+fmt(now)}</b><br>Launch and copy overhead ${fmt(S.G.ovh)}. Warps of 32 points move in lockstep: ${Math.round(S.G.eff*100)}% of lane work is useful, the rest is waiting for the slowest ray in the warp.`;
 if(ts-t0<dur)raf=requestAnimationFrame(frame);}
function run(){R=render(...RES[st.res]);S=schedule(R);
 document.getElementById('fv').textContent=facesN().toLocaleString();
 document.getElementById('csub').textContent=`6 cores × ${SPEC.cpu.w[st.prec]} SIMD lanes · ${(SPEC.cpu[st.prec]/1e12).toFixed(2)} TFLOPS peak in float${st.prec}`;
 document.getElementById('gsub').textContent=`2,560 lanes = 80 warps × 32 · ${(SPEC.gpu[st.prec]/1e12).toFixed(2)} TFLOPS peak in float${st.prec}${st.prec==64?' (1/32 rate)':''}`;
 const sp=S.C.T/S.G.T;document.getElementById('verdict').innerHTML=sp>=1?`GPU is <b style="font-weight:500">${sp.toFixed(1)}× faster</b> on ${(R.W*R.H).toLocaleString()} points, ${facesN().toLocaleString()} faces, float${st.prec}.`:`CPU is <b style="font-weight:500">${(1/sp).toFixed(1)}× faster</b> on ${(R.W*R.H).toLocaleString()} points, ${facesN().toLocaleString()} faces, float${st.prec}.`;
 cancelAnimationFrame(raf);t0=performance.now();raf=requestAnimationFrame(frame);}
function seg(id,key,num){document.querySelectorAll('#'+id+' button').forEach(b=>b.addEventListener('click',()=>{document.querySelectorAll('#'+id+' button').forEach(x=>x.classList.remove('on'));b.classList.add('on');st[key]=num?+b.dataset.v:b.dataset.v;if(key==='view'){cancelAnimationFrame(raf);frame(t0+dur);}else run();}));}
seg('prec','prec',true);seg('res','res',true);seg('view','view',false);
document.getElementById('faces').addEventListener('input',e=>{st.faces=+e.target.value;run();});
document.getElementById('run').addEventListener('click',run);
run();
</script>
</body></html>
```
<!-- context:end -->

## Connections
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `conceptually_related_to` [INFERRED]
- [[imgcpu-gpu.png]] - `references` [EXTRACTED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages