---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Step 1 Commands and Report"
location: "L451"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Step_1_Commands_and_Report
---

# Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:451-490](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:451)

```html
function buildReport() {
  const side = $('side'), f = report.file, s = report.summary;
  side.appendChild(el('h1', f.name));
  side.appendChild(el('p', [f.format, f.application_protocol, plural(report.accounting.instances, 'instance', 'instances'),
                            plural(f.lines, 'line', 'lines')].filter(Boolean).join(' · '), 'dim'));
  if (f.originating_system || f.preprocessor) {
    side.appendChild(el('p', 'File exported by ' + [f.originating_system, f.preprocessor].filter(Boolean).join(' / '), 'dim'));
  }
  const status = s.errors > 0 ? ['Read, with ' + plural(s.errors, 'error', 'errors') + ' and ' + plural(s.warnings, 'warning', 'warnings'), 'bad']
               : s.warnings > 0 ? ['Read, with ' + plural(s.warnings, 'warning', 'warnings'), 'warn']
               : ['Read without errors or warnings', 'good'];
  side.appendChild(el('p', status[0], status[1]));
  if (!f.complete) side.appendChild(el('p', 'The file is not complete: its end was not reached in good order.', 'bad'));

  section(side, 'Model');
  table(side, null, [
    ['Parts', s.parts], ['Solids', s.solids + ' (' + s.solids_closed + ' closed)'],
    ['Faces', s.faces + ':  ' + kinds(s.faces_by_kind)], ['Edges', s.edges + ':  ' + kinds(s.edges_by_kind)],
    ['Vertices', s.vertices], ['Placed parts', model.instances.length]]);
  if (s.faces_not_exact > 0) {
    side.appendChild(el('p', plural(s.faces_not_exact, 'face is', 'faces are') +
        ' not evaluated exactly yet: a surface or an edge curve that is read later.', 'warn'));
  }

  section(side, 'Units');
  table(side, ['Part', 'Length', 'Converted', 'Angle'], report.parts.map((p, i) => [
    (i + 1) + (p.name ? ' "' + p.name + '"' : ''), p.units.length,
    p.units.length_to_mm === 1 ? 'none (already mm)' : '× ' + fmt(p.units.length_to_mm) + ' to mm',
    p.units.angle + (p.units.stated ? '' : ' (not stated: assumed)')]));

  section(side, 'Bounding box (mm)');
  if (s.box_mm) {
    table(side, null, [['min', vec(s.box_mm.min)], ['max', vec(s.box_mm.max)],
                       ['size', s.box_mm.size.map(fmt).join(' × ')]]).className = 'mono';
  } else {
    side.appendChild(el('p', 'None: there is nothing to measure.', 'warn'));
  }
  side.appendChild(el('p', 'Of vertices and edges. Exact along lines, circles and ellipses, within ' +
      fmt(s.box.spline_tolerance_mm) + ' mm along B-spline edges.', 'dim'));
  if (s.box.faces_beyond_edges > 0) {
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]]
<!-- context:end -->

## Connections
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `references` [INFERRED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [INFERRED]
- [[The inspection tool fg inspect file --json]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Step_1_Commands_and_Report