---
source_file: "docs/interactives/index.html"
type: "rationale"
community: "Explainer Pages"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# GPU figures from AMD (RX 9070 XT), TechPowerUp (RTX 5090) and the NVIDIA H200 datasheet; all illustrative until step 4 measures them

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesindex.html|docs/interactives/index.html]] · [docs/interactives/index.html:61-70](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/index.html:61)

```html
</div></main>
<footer class="band"><div class="wrap">GPU specs: AMD (RX 9070 XT), TechPowerUp (RTX 5090), NVIDIA H200 datasheet. fieldgeom design from its repository's ARCHITECTURE and spec documents. All numbers illustrative until fieldgeom's step 4 GPU speed check measures them.</div></footer>
<script>
{
const frames=[...document.querySelectorAll('iframe')];
frames.forEach(f=>{f.style.height=(f.dataset.h||520)+'px';});
window.addEventListener('message',e=>{const d=e.data;if(!d||typeof d.fgH!=='number')return;for(const f of frames){if(f.contentWindow===e.source){f.style.height=Math.max(120,Math.min(d.fgH,3000))+'px';}}});
}
</script>
</body></html>
```
<!-- context:end -->

## Connections
- [[Five devices compared i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency]] - `references` [EXTRACTED]
- [[Step 4 GPU speed check at equal error bound]] - `references` [EXTRACTED]
- [[interactivesindex.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Explainer_Pages