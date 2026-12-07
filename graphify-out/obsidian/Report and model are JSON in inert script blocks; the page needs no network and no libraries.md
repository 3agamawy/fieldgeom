---
source_file: "apps/fg/view_page.html"
type: "rationale"
community: "Community 11"
location: "L76"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_11
---

# Report and model are JSON in inert script blocks; the page needs no network and no libraries

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The page must open from the file alone, on any machine

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:76-100](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:76)

```html
      <div id="layers">Layers
        <label class="hidden"><input type="checkbox" id="layer-surface" checked> shaded surface</label>
        <label><input type="checkbox" id="layer-edges" checked> edges</label>
        <label><input type="checkbox" id="layer-chords" checked> edges not drawn</label>
      </div>
      <div id="slicebar">Slice
        <label><input type="radio" name="slice-axis" value="off"> off</label>
        <label><input type="radio" name="slice-axis" value="x"> x</label>
        <label><input type="radio" name="slice-axis" value="y"> y</label>
        <label><input type="radio" name="slice-axis" value="z"> z</label>
        <input type="range" id="slice-at" min="0" max="0" step="1" value="0">
        <span id="slice-pos" class="mono"></span>
        <select id="slice-layer">
          <option value="distance">distance</option>
          <option value="face">nearest face</option>
          <option value="bound">error bound</option>
          <option value="status">status</option>
        </select>
      </div>
      <div><button id="fit">Fit</button></div>
    </div>
    <div id="fail"></div>
    <div id="bottom"><div id="pick" class="dim"></div><div id="readout"></div></div>
  </main>
</div>
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_11