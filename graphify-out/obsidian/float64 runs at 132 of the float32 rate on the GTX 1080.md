---
source_file: "docs/interactives/w06-cpu-gpu-fields.html"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L88"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/GPU_Plan_and_Thesis_Check
---

# float64 runs at 1/32 of the float32 rate on the GTX 1080

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]] · [docs/interactives/w06-cpu-gpu-fields.html:88-97](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w06-cpu-gpu-fields.html:88)

```html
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
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `conceptually_related_to` [INFERRED]
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - `conceptually_related_to` [INFERRED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/GPU_Plan_and_Thesis_Check