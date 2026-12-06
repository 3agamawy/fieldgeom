---
source_file: "docs/interactives/w09-gpu-generations.html"
type: "rationale"
community: "Explainer Pages"
location: "L76"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Explainer_Pages
---

# For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]] · [docs/interactives/w09-gpu-generations.html:76-83](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w09-gpu-generations.html:76)

```html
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
- [[GPU launch and copy overhead decides small jobs]] - `semantically_similar_to` [INFERRED]
- [[The API is batch-first arrays in, arrays out]] - `conceptually_related_to` [INFERRED]
- [[interactivesw09-gpu-generations.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Explainer_Pages