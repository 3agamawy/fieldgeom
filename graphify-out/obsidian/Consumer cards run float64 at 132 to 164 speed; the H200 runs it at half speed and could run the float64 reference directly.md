---
source_file: "docs/interactives/w09-gpu-generations.html"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L75"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Consumer cards run float64 at 1/32 to 1/64 speed; the H200 runs it at half speed and could run the float64 reference directly

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]] · [docs/interactives/w09-gpu-generations.html:75-83](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w09-gpu-generations.html:75)

```html
 else n=`<b>float64:</b> consumer cards run float64 at 1/32 to 1/64 speed, so the 5090 is only ${(base/f.tot).toFixed(0)}× the 1080. The H200 runs float64 at half its float32 rate: ${(f.tot/h.tot).toFixed(0)}× faster than a 5090 here. That's the card that could run fieldgeom's float64 reference directly.`;
 if(st.job==='insp')n+=` For 1M points, copying over PCIe is a large share of GPU time: keeping data on the GPU matters as much as the chip.`;
 document.getElementById('note').innerHTML=n;}
function seg(id,key,num){document.querySelectorAll('#'+id+' button').forEach(b=>b.addEventListener('click',()=>{document.querySelectorAll('#'+id+' button').forEach(x=>x.classList.remove('on'));b.classList.add('on');st[key]=num?+b.dataset.v:b.dataset.v;draw();}));}
seg('job','job',false);seg('prec','prec',true);seg('cert','cert',true);
document.getElementById('faces').addEventListener('input',e=>{st.faces=+e.target.value;draw();});
draw();
</script>
</body></html>
```
<!-- context:end -->

## Connections
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `conceptually_related_to` [INFERRED]
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `conceptually_related_to` [INFERRED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `conceptually_related_to` [INFERRED]
- [[interactivesw09-gpu-generations.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping