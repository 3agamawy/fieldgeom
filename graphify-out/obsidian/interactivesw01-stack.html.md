---
source_file: "docs/interactives/w01-stack.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w01-stack.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w01-stack.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w01-stack.html) · 34 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (34 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>B-rep kernel vs fieldgeom</title><script src="shim.js"></script></head><body>
> <svg width="100%" viewBox="0 0 680 540" role="img"><title>B-rep kernel versus fieldgeom</title><desc>Two columns comparing the layers of a B-rep kernel like Open CASCADE or Parasolid with fieldgeom's GPU-native analytic field engine, from import to output.</desc><defs><marker id="arrow" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse"><path d="M2 1 …
> <text class="th" x="185" y="52" text-anchor="middle">Open CASCADE / Parasolid</text>
> <text class="th" x="495" y="52" text-anchor="middle">fieldgeom</text>
>
> <g class="node c-gray"><rect x="40" y="80" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="185" y="100" text-anchor="middle" dominant-baseline="central">STEP, IGES, native files</text><text class="ts" x="185" y="118" text-anchor="middle" dominant-baseline="central">Builds an editable B-rep</text></g>
> <g class="node c-teal"><rect x="350" y="80" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="495" y="100" text-anchor="middle" dominant-baseline="central">STEP read-only, STL</text><text class="ts" x="495" y="118" text-anchor="middle" dominant-baseline="central">Faces become field leaves</text></g>
>
> <line x1="185" y1="138" x2="185" y2="154" class="arr" marker-end="url(#arrow)"/><line x1="495" y1="138" x2="495" y2="154" class="arr" marker-end="url(#arrow)"/>
>
> <g class="node c-gray"><rect x="40" y="156" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="185" y="176" text-anchor="middle" dominant-baseline="central">B-rep topology + NURBS</text><text class="ts" x="185" y="194" text-anchor="middle" dominant-baseline="central">Face, edge, vertex graph</text></g>
> <g class="node c-teal"><rect x="350" y="156" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="495" y="176" text-anchor="middle" dominant-baseline="central">Analytic SDF field graph</text><text class="ts" x="495" y="194" text-anchor="middle" dominant-baseline="central">Leaves plus min, max, offset</text></g>
>
> <line x1="185" y1="214" x2="185" y2="230" class="arr" marker-end="url(#arrow)"/><line x1="495" y1="214" x2="495" y2="230" class="arr" marker-end="url(#arrow)"/>
>
> <g class="node c-gray"><rect x="40" y="232" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="185" y="252" text-anchor="middle" dominant-baseline="central">Surface intersection</text><text class="ts" x="185" y="270" text-anchor="middle" dominant-baseline="central">Hard, case by case</text></g>
> <g class="node c-teal"><rect x="350" y="232" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="495" y="252" text-anchor="middle" dominant-baseline="central">Evaluate f(p) in batch</text><text class="ts" x="495" y="270" text-anchor="middle" dominant-baseline="central">Distance, face id, bound</text></g>
>
> <line x1="185" y1="290" x2="185" y2="306" class="arr" marker-end="url(#arrow)"/><line x1="495" y1="290" x2="495" y2="306" class="arr" marker-end="url(#arrow)"/>
>
> <g class="node c-gray"><rect x="40" y="308" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="185" y="328" text-anchor="middle" dominant-baseline="central">Booleans rebuild topology</text><text class="ts" x="185" y="346" text-anchor="middle" dominant-baseline="central">Split, trim, sew faces</text></g>
> <g class="node c-teal"><rect x="350" y="308" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="495" y="328" text-anchor="middle" dominant-baseline="central">Booleans are min / max</text><text class="ts" x="495" y="346" text-anchor="middle" dominant-baseline="central">No topology to rebuild</text></g>
>
> <line x1="185" y1="366" x2="185" y2="382" class="arr" marker-end="url(#arrow)"/><line x1="495" y1="366" x2="495" y2="382" class="arr" marker-end="url(#arrow)"/>
>
> <g class="node c-gray"><rect x="40" y="384" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="185" y="404" text-anchor="middle" dominant-baseline="central">CPU, mostly serial</text><text class="ts" x="185" y="422" text-anchor="middle" dominant-baseline="central">Tolerances and healing</text></g>
> <g class="node c-teal"><rect x="350" y="384" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="495" y="404" text-anchor="middle" dominant-baseline="central">GPU-native, brick cache</text><text class="ts" x="495" y="422" text-anchor="middle" dominant-baseline="central">Certified error bound</text></g>
>
> <line x1="185" y1="442" x2="185" y2="458" class="arr" marker-end="url(#arrow)"/><line x1="495" y1="442" x2="495" y2="458" class="arr" marker-end="url(#arrow)"/>
>
> <g class="node c-gray"><rect x="40" y="460" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="185" y="480" text-anchor="middle" dominant-baseline="central">Tessellate, then render</text><text class="ts" x="185" y="498" text-anchor="middle" dominant-baseline="central">GPU only draws triangles</text></g>
> <g class="node c-teal"><rect x="350" y="460" width="290" height="56" rx="8" stroke-width="0.5"/><text class="th" x="495" y="480" text-anchor="middle" dominant-baseline="central">Query the field directly</text><text class="ts" x="495" y="498" text-anchor="middle" dominant-baseline="central">Ray, slice, probe, mesh</text></g>
> </svg>
> </body></html>
> ```

Groups it belongs to:

- Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D: with [[interactivesw02-plate-2d.html]], [[interactivesw03-face-set.html]], [[interactivesw04-bvh.html]], [[interactivesw05-plate-3d.html]]
<!-- context:end -->

## Connections
- [[B-rep kernel column (Open CASCADE, Parasolid) editable B-rep, topology and NURBS, case-by-case surface intersection, Booleans rebuild topology, mostly serial CPU with healing, tessellate then render]] - `references` [EXTRACTED]
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Part one B-rep versus field (w01 to w05)]] - `references` [EXTRACTED]
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages