---
source_file: "apps/fg/view_page.html"
type: "rationale"
community: "Community 380"
location: "L76"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_380
---

# Report and model are JSON in inert script blocks; the page needs no network and no libraries

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The page must open from the file alone, on any machine

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:76-100](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:76)

```html
  /* A narrow window: the drawing first, the report under it, and the page scrolls. */
  @media (max-width: 900px) {
    html, body, #app { height: auto; }
    #app { flex-direction: column-reverse; }
    #stage { flex: none; height: 80vh; min-height: 460px; }
    #left { width: auto; height: auto; overflow: visible; border-right: 0; border-top: 1px solid var(--line); }
    #bottom { flex-direction: column; align-items: stretch; gap: 6px; }
    #pick, #readout { width: auto; max-width: none; }
  }
</style>
</head>
<body>
<div id="app">
  <aside id="left"><div id="head"></div>
    <div id="legend"><div class="label">On the drawing now</div><div id="surface-legend"></div><div id="edge-legend"></div>
      <div id="section-legend"></div><div id="slice-legend"></div></div>
    <div id="side"></div></aside>
  <main id="stage">
    <canvas id="gl"></canvas>
    <div id="bar">
      <div>Colour by
        <label><input type="radio" name="mode" value="face" checked> face</label>
        <label><input type="radio" name="mode" value="instance"> instance</label>
        <label><input type="radio" name="mode" value="curve"> curve kind</label>
        <label class="hidden"><input type="radio" name="mode" value="plain"> plain</label>
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_380