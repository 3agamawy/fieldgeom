---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 165"
location: "L451"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_165
---

# Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:451-475](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:451)

```html
      let c;
      if (layer === 'distance' && (s.status[k00] | s.status[k10] | s.status[k01] | s.status[k11])) {
        c = CHEQUER(px, py);
      } else if (layer === 'distance') {
        const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
                  (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
        const t = Math.sqrt(Math.min(1, Math.abs(d) / sliceReach));
        c = d < 0 ? mix(INSIDE[0], INSIDE[1], t) : mix(OUTSIDE[0], OUTSIDE[1], t);
        const f = Math.abs(d) / sliceStep;
        if (Math.abs(f - Math.round(f)) * sliceStep < line) c = mix(c, [20, 23, 28], 0.4);
        if (Math.abs(d) < 1.5 * line) c = [255, 255, 255];
      } else if (layer === 'bound') {
        // The largest bound of the four samples around: a bound is never drawn smaller than it is.
        c = boundColour(Math.max(s.bound[k00], s.bound[k10], s.bound[k01], s.bound[k11])) ||
            CHEQUER(px, py);
      } else if (layer === 'status') {
        c = STATUS_COLOUR[s.status[near]] || STATUS_COLOUR[2];
      } else {
        c = s.patch[near] ? hue(s.patch[near]) : [60, 62, 70];
      }
      const o = (py * w + px) * 4;
      data[o] = c[0]; data[o + 1] = c[1]; data[o + 2] = c[2]; data[o + 3] = 255;
    }
  }
  return { w, h, data, smooth };
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]]
<!-- context:end -->

## Connections
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `references` [INFERRED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [INFERRED]
- [[The inspection tool fg inspect file --json]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_165