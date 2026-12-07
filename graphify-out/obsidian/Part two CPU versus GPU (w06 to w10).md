---
source_file: "docs/interactives/index.html"
type: "concept"
community: "Community 5"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_5
---

# Part two: CPU versus GPU (w06 to w10)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesindex.html|docs/interactives/index.html]] · [docs/interactives/index.html:53-74](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/index.html:53)

```html
<p class="part">Part two: CPU versus GPU</p>
<section id="cpu-gpu"><div class="sh"><span class="no">6</span><div><h2>Large float32 field jobs belong on the GPU; small jobs and float64 favour the CPU</h2><p class="dek">An i7-8700K and a GTX 1080 render the same field. Try float64, the smallest job, and the cost-per-point view.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w06-cpu-gpu-fields.html" title="CPU vs G …
<section id="brep-race"><div class="sh"><span class="no">7</span><div><h2>B-rep booleans form a serial chain a GPU cannot shorten</h2><p class="dek">Drilling holes, tessellating and drawing, three ways: all CPU, the usual split, and the kernel pushed onto the GPU.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w07-brep-pipeline.html" title="B-rep pipeline race" data-h …
<section id="head-to-head"><div class="sh"><span class="no">8</span><div><h2>B-rep on CPU against field on GPU: fields win edits and queries, triangles win redraws</h2><p class="dek">Four jobs on one plate, on a shared time scale.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w08-brep-vs-field.html" title="B-rep on CPU vs field on GPU" data-h="640" loading="lazy"></i …
<section id="generations"><div class="sh"><span class="no">9</span><div><h2>The RTX 5090 leads in float32; only the H200 is fast in float64</h2><p class="dek">Field jobs across five chips on a log time scale. The RX 9070 XT stands in for the unreleased "9080".</p></div></div><span class="tag m">Modelled from peak specs, not measured</span><iframe src="w09-gpu-generations.html" title="Field perform …
<section id="two-chips"><div class="sh"><span class="no">10</span><div><h2>Race any two chips: bigger GPUs need bigger batches</h2><p class="dek">Pick any two of the CPU, GTX 1080, RX 9070 XT, RTX 5090 and H200 and watch the warp grid fill.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w10-two-chip-race.html" title="Two-chip field render race" data-h="800" loading="l …
<p class="part">Part three: one representation end to end</p>
<section id="stack"><div class="sh"><span class="no">11</span><div><h2>One field through design, viewing, machining and inspection removes every translation</h2><p class="dek">Make an edit or trace a defect, and compare a translated stack with a field-native one.</p></div></div><span class="tag m">Example values, not measured</span><iframe src="w11-whole-stack.html" title="Fields through the whole …
<p class="part">Part four: what is built, and what the tests measured</p>
<section id="step2"><div class="sh"><span class="no">12</span><div><h2>Step 2: a file becomes a field, the shape file is the model, features check themselves</h2><p class="dek">Four tabs, one for each part of step 2: probe an imported slice, edit a shape file, widen a hole until the feature layer objects, and count crossings at a joint of a curved edge.</p></div></div><span class="tag">Illustratio …
<section id="tests"><div class="sh"><span class="no">13</span><div><h2>Every pass criterion so far, with what was measured</h2><p class="dek">Step 1 and the four parts of step 2, the 1,588 public files, the check against Open CASCADE on 26,956,671 points, and the two fixes it led to.</p></div></div><span class="tag">Measured</span><iframe src="w13-tests.html" title="What the tests proved" data-h=" …
<section id="witness"><div class="sh"><span class="no">14</span><div><h2>Certified or bound-only: the witness check, on a slice of a real shape file</h2><p class="dek">Drag a probe around a block with two holes and a pocket: where the nearest point of the winning term falls in an opening, the value is only a lower bound.</p></div></div><span class="tag">Illustration, same counts as the engine on t …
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
- [[interactivesindex.html]] - `references` [EXTRACTED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]
- [[interactivesw07-brep-pipeline.html]] - `references` [EXTRACTED]
- [[interactivesw08-brep-vs-field.html]] - `references` [EXTRACTED]
- [[interactivesw09-gpu-generations.html]] - `references` [EXTRACTED]
- [[interactivesw10-two-chip-race.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_5