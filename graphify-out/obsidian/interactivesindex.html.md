---
source_file: "docs/interactives/index.html"
type: "document"
community: "Community 5"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_5
---

# interactives/index.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/index.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/index.html) · 74 lines

Recent commits:

- 2026-12-06 · `c23ddbba7` · docs: interactives for step 2, the test results and the witness check
- 2026-12-04 · `b0815fe86` · docs: interactive explainers in the README

> [!abstract]- Full source (74 lines)
> ```html
> <!DOCTYPE html>
> <html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
> <title>fieldgeom explained</title>
> <link rel="preconnect" href="https://fonts.googleapis.com"><link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
> <link href="https://fonts.googleapis.com/css2?family=Overpass:wght@400;500;800&display=swap" rel="stylesheet">
> <style>
> /* VOICE: engineering explainer, calm and exact
>    IDEA: a survey map legend: eleven numbered map sheets of one territory
>    PICTURE: each interactive is the picture, full width in its own sheet
>    COLOUR and TYPE: sea blue band, land paper, contour brown, ink; Overpass
>    LAYOUT: header band, section links, then sheets stacked one column */
> :root{color-scheme:light dark;--bg:light-dark(#fbfbf2,#0d1c24);--ink:light-dark(#13242e,#e7eee9);--sea:light-dark(#bfe3ee,#123542);--sheet:light-dark(#ffffff,#13262f);--rule:light-dark(#d9d6c6,#24404c);--contour:light-dark(#a8551b,#e39a5e);--muted:light-dark(#4d5c63,#9fb2b8);--accent:#d6127e}
> :root[data-theme=light]{color-scheme:light}:root[data-theme=dark]{color-scheme:dark}
> *{box-sizing:border-box;min-width:0}
> body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.6 "Overpass",system-ui,sans-serif;overflow-x:clip}
> .band{padding:clamp(28px,4vw,64px) max(5vw,16px)}
> header.band{background:var(--sea);padding-bottom:28px}
> .wrap{max-width:1100px;margin:0 auto}
> h1{font-weight:800;font-size:clamp(32px,5vw,50px);line-height:1.05;margin:0 0 14px;text-wrap:balance}
> .lede{max-width:68ch;font-size:17px;margin:0 0 10px}
> .status{font-size:14px;color:var(--muted);margin:0}
> nav.scroll{display:flex;gap:6px;flex-wrap:wrap;margin-top:22px}
> nav a{flex:none;font-size:13px;color:var(--ink);text-decoration:none;border:1px solid color-mix(in srgb,var(--ink) 25%,transparent);border-radius:999px;padding:6px 12px;min-height:32px;display:inline-flex;align-items:center}
> nav a:hover,nav a:focus-visible{border-color:var(--contour);outline:none;color:var(--contour)}
> .part{font-weight:800;font-size:13px;color:var(--contour);margin:46px 0 8px;letter-spacing:0}
> section{background:var(--sheet);border:1px solid var(--rule);border-radius:14px;padding:clamp(16px,2.5vw,28px);margin:0 0 22px}
> .sh{display:flex;gap:14px;align-items:baseline}
> .no{font-weight:800;color:var(--contour);font-size:18px;flex:none;width:2ch}
> h2{font-weight:800;font-size:clamp(20px,2.4vw,26px);line-height:1.15;margin:0 0 6px;text-wrap:balance}
> .dek{color:var(--muted);margin:0 0 10px;max-width:72ch}
> .tag{display:inline-block;font-size:12px;border-radius:999px;padding:2px 10px;margin:0 6px 12px 0;border:1px solid var(--rule);color:var(--muted)}
> .tag.m{border-color:var(--accent);color:var(--accent)}
> iframe{display:block;width:100%;border:0;height:520px;background:transparent}
> footer{color:var(--muted);font-size:14px;padding-top:0}
> html{scroll-padding-top:20px}
> @media(max-width:600px){.sh{gap:8px}.no{font-size:15px}}
> </style></head><body>
> <header class="band"><div class="wrap">
> <h1>Why fieldgeom models with fields, and why it runs them on the GPU</h1>
> <p class="lede">Fourteen interactives, in the order they were built. They compare a B-rep kernel (Parasolid, Open CASCADE) with fieldgeom's analytic distance fields, walk through how an imported part becomes a field, then race CPUs against GPUs, from a 2016 GTX 1080 to an H200.</p>
> <p class="status">fieldgeom is in early development: pages 1 to 11 show its planned design, drawn with simple primitives, not its code. Every timing is modelled from peak specs, not measured. Pages 12 to 14 show what step 2 built, and page 13 holds only measured results.</p>
> <nav class="scroll" aria-label="Sections">
> <a href="#kernels">1 Two kernels</a><a href="#plate-2d">2 Plate in 2D</a><a href="#face-set">3 Face-set leaf</a><a href="#bvh">4 BVH</a><a href="#plate-3d">5 Plate in 3D</a><a href="#cpu-gpu">6 CPU vs GPU</a><a href="#brep-race">7 B-rep pipeline</a><a href="#head-to-head">8 B-rep vs field</a><a href="#generations">9 GPU generations</a><a href="#two-chips">10 Two-chip race</a><a href="#stack">11 Wh …
> </nav>
> </div></header>
> <main class="band"><div class="wrap">
> <p class="part" style="margin-top:0">Part one: B-rep versus field</p>
> <section id="kernels"><div class="sh"><span class="no">1</span><div><h2>The two kernels share import and output; everything between differs</h2><p class="dek">Layer by layer, a B-rep kernel next to fieldgeom: topology and surface intersection on one side, a field graph evaluated in batches on the other.</p></div></div><iframe src="w01-stack.html" title="B-rep kernel vs fieldgeom layers" data-h="56 …
> <section id="plate-2d"><div class="sh"><span class="no">2</span><div><h2>Move the hole: the B-rep rebuilds its topology, the field changes one number</h2><p class="dek">Slide the hole across the plate's edge and watch the edge and vertex counts change. Hover the field to probe distance.</p></div></div><span class="tag">Illustration, 2D slice</span><iframe src="w02-plate-2d.html" title="Plate with  …
> <section id="face-set"><div class="sh"><span class="no">3</span><div><h2>A face-set leaf measures every face, keeps the closest, and reads the sign from its normal</h2><p class="dek">How an imported STEP solid answers one query: distance, inside or outside, and which face it came from.</p></div></div><span class="tag">Illustration, 2D slice</span><iframe src="w03-face-set.html" title="Face-set lea …
> <section id="bvh"><div class="sh"><span class="no">4</span><div><h2>A BVH skips every box farther away than the best face found so far</h2><p class="dek">Nested boxes let a query measure a handful of faces and still return exactly the same answer.</p></div></div><span class="tag">Illustration</span><iframe src="w04-bvh.html" title="Bounding volume hierarchy" data-h="420" loading="lazy"></iframe></ …
> <section id="plate-3d"><div class="sh"><span class="no">5</span><div><h2>In 3D the field fills all of space: offset shells and an empty probe sphere</h2><p class="dek">Drag to orbit both views. Push the hole through the side to split a face on the B-rep; hover near the field to drop a probe.</p></div></div><span class="tag">Illustration, live ray-marched</span><iframe src="w05-plate-3d.html" title …
> <p class="part">Part two: CPU versus GPU</p>
> <section id="cpu-gpu"><div class="sh"><span class="no">6</span><div><h2>Large float32 field jobs belong on the GPU; small jobs and float64 favour the CPU</h2><p class="dek">An i7-8700K and a GTX 1080 render the same field. Try float64, the smallest job, and the cost-per-point view.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w06-cpu-gpu-fields.html" title="CPU vs G …
> <section id="brep-race"><div class="sh"><span class="no">7</span><div><h2>B-rep booleans form a serial chain a GPU cannot shorten</h2><p class="dek">Drilling holes, tessellating and drawing, three ways: all CPU, the usual split, and the kernel pushed onto the GPU.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w07-brep-pipeline.html" title="B-rep pipeline race" data-h …
> <section id="head-to-head"><div class="sh"><span class="no">8</span><div><h2>B-rep on CPU against field on GPU: fields win edits and queries, triangles win redraws</h2><p class="dek">Four jobs on one plate, on a shared time scale.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w08-brep-vs-field.html" title="B-rep on CPU vs field on GPU" data-h="640" loading="lazy"></i …
> <section id="generations"><div class="sh"><span class="no">9</span><div><h2>The RTX 5090 leads in float32; only the H200 is fast in float64</h2><p class="dek">Field jobs across five chips on a log time scale. The RX 9070 XT stands in for the unreleased "9080".</p></div></div><span class="tag m">Modelled from peak specs, not measured</span><iframe src="w09-gpu-generations.html" title="Field perform …
> <section id="two-chips"><div class="sh"><span class="no">10</span><div><h2>Race any two chips: bigger GPUs need bigger batches</h2><p class="dek">Pick any two of the CPU, GTX 1080, RX 9070 XT, RTX 5090 and H200 and watch the warp grid fill.</p></div></div><span class="tag m">Modelled, not measured</span><iframe src="w10-two-chip-race.html" title="Two-chip field render race" data-h="800" loading="l …
> <p class="part">Part three: one representation end to end</p>
> <section id="stack"><div class="sh"><span class="no">11</span><div><h2>One field through design, viewing, machining and inspection removes every translation</h2><p class="dek">Make an edit or trace a defect, and compare a translated stack with a field-native one.</p></div></div><span class="tag m">Example values, not measured</span><iframe src="w11-whole-stack.html" title="Fields through the whole …
> <p class="part">Part four: what is built, and what the tests measured</p>
> <section id="step2"><div class="sh"><span class="no">12</span><div><h2>Step 2: a file becomes a field, the shape file is the model, features check themselves</h2><p class="dek">Four tabs, one for each part of step 2: probe an imported slice, edit a shape file, widen a hole until the feature layer objects, and count crossings at a joint of a curved edge.</p></div></div><span class="tag">Illustratio …
> <section id="tests"><div class="sh"><span class="no">13</span><div><h2>Every pass criterion so far, with what was measured</h2><p class="dek">Step 1 and the four parts of step 2, the 1,588 public files, the check against Open CASCADE on 26,956,671 points, and the two fixes it led to.</p></div></div><span class="tag">Measured</span><iframe src="w13-tests.html" title="What the tests proved" data-h=" …
> <section id="witness"><div class="sh"><span class="no">14</span><div><h2>Certified or bound-only: the witness check, on a slice of a real shape file</h2><p class="dek">Drag a probe around a block with two holes and a pocket: where the nearest point of the winning term falls in an opening, the value is only a lower bound.</p></div></div><span class="tag">Illustration, same counts as the engine on t …
> </div></main>
> <footer class="band"><div class="wrap">GPU specs: AMD (RX 9070 XT), TechPowerUp (RTX 5090), NVIDIA H200 datasheet. fieldgeom design from its repository's ARCHITECTURE and spec documents. All numbers illustrative until fieldgeom's step 4 GPU speed check measures them.</div></footer>
> <script>
> {
> const frames=[...document.querySelectorAll('iframe')];
> frames.forEach(f=>{f.style.height=(f.dataset.h||520)+'px';});
> window.addEventListener('message',e=>{const d=e.data;if(!d||typeof d.fgH!=='number')return;for(const f of frames){if(f.contentWindow===e.source){f.style.height=Math.max(120,Math.min(d.fgH,3000))+'px';}}});
> }
> </script>
> </body></html>
> ```
<!-- context:end -->

## Connections
- [[Each page sits in an iframe whose height follows a message (fgH) posted through shim.js]] - `references` [EXTRACTED]
- [[GPU figures from AMD (RX 9070 XT), TechPowerUp (RTX 5090) and the NVIDIA H200 datasheet; all illustrative until step 4 measures them]] - `references` [EXTRACTED]
- [[Part one B-rep versus field (w01 to w05)]] - `references` [EXTRACTED]
- [[Part three fields through the whole stack (w11)]] - `references` [EXTRACTED]
- [[Part two CPU versus GPU (w06 to w10)]] - `references` [EXTRACTED]
- [[Served by GitHub Pages from docs on main (docs.nojekyll)]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_5