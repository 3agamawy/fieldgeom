---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 317"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_317
---

# Report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:37](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:37)

```text
export function Report({ view }: { view: View }) {
  const { file, summary: s, parts, census, diagnostics } = view.report;
  // Everything in the file that did not become part of the field, with the reason.
  const all = [...diagnostics.items, ...view.field.diagnostics];
  const serious = all.filter((d) => d.severity !== 'info');
  const notes = all.filter((d) => d.severity === 'info');
  const left = census.filter((c) => ['deferred', 'unsupported', 'unknown'].includes(c.treatment) || c.reported > 0);
  const errors = all.filter((d) => d.severity === 'error' || d.severity === 'fatal').length;
  const prints = view.field.fingerprint
    ? [{ print: view.field.fingerprint, name: undefined }]
    : view.outline.parts.flatMap((p) => p.fingerprints.map((print, i) =>
        ({ print, name: view.outline.parts.length > 1 || i > 0 ? `${p.name} ${p.fingerprints.length > 1 ? i + 1 : ''}` : undefined })));
  return (
    <section>
      <h1>{file.name}</h1>
      <p id="verdict" className={errors ? 'bad' : serious.length ? 'warn' : 'good'}>
        {errors ? `Read, with ${plural(errors, 'error')}` : serious.length ? `Read, with ${plural(serious.length, 'warning')}` : 'Read without errors or warnings'}
      </p>
      {!file.complete && !view.field.design && <p className="bad">The file is cut short.</p>}
      {!view.field.solid && <p className="bad">Nothing in it can be evaluated: there is no solid to look at.</p>}
      <table><tbody>
        {!view.field.design && <>
          <tr><th>Contents</th><td>{plural(s.parts, 'part')}, {plural(s.solids, 'solid')} ({s.solids_closed} closed), {plural(s.faces, 'face')}</td></tr>
          <tr><th>Faces</th><td>{Object.entries(s.faces_by_kind).filter(([, n]) => n > 0).map(([k, n]) => `${n} ${k}`).join(', ')}</td></tr>
          {s.faces_not_exact > 0 && <tr><th /><td className="warn">{plural(s.faces_not_exact, 'face')} not evaluated exactly</td></tr>}
          {parts.length > 0 && <tr><th>Units</th><td>{[...new Set(parts.map((p) => p.units.length + (p.units.length_to_mm === 1 ? '' : `, × ${p.units.length_to_mm} to mm`)))].join('; ')}</td></tr>}
          {parts.length > 0 && <tr><th>Gaps in the file</th><td>up to {mm(Math.max(...parts.map((p) => p.measured_tolerance_mm)), 9)} mm</td></tr>}
        </>}
        {view.field.design && <tr><th>Kind</th><td>a design written as a field, without STEP</td></tr>}
        {s.box_mm && <tr><th>Size, mm</th><td className="mono">{s.box_mm.size.map((x) => mm(x)).join(' × ')}</td></tr>}
        {!s.box_mm && view.field.box && <tr><th>Size, mm</th><td className="mono">{view.field.box[1].map((h, i) => mm(h - view.field.box![0][i]!)).join(' × ')}</td></tr>}
      </tbody></table>
      <h2>Not read</h2>
      <div id="not-read">
        {left.length === 0 && serious.length === 0 && <p className="good">Nothing was left out.</p>}
        {left.length > 0 && <table><tbody>{left.map((c) => (
          <tr key={c.type}><th>{c.count} ×</th><td className="mono long">{c.type.split('+').join(' + ')}</td><td className="dim">{c.treatment}</td></tr>
        ))}</tbody></table>}
        {serious.length > 0 && <Fold title={plural(serious.length, 'error or warning', 'errors and warnings')} open={serious.length <= 12}>{() => <Issues list={serious} />}</Fold>}
        {notes.length > 0 && <Fold title={plural(notes.length, 'note')}>{() => <Issues list={notes} />}</Fold>}
      </div>
      {(view.field.seams?.length ?? 0) > 0 && <><h2>Loosest seams</h2>
        <div id="seams">
          <p className="dim">Where the file's edges and faces miss each other most. A distance is trusted to twice the gap of the seams near it.</p>
          {view.field.seams!.map((seam, i) => <div key={i} className="mono seam">
            {seamLine(seam, view.outline.parts.length > 1 ? view.outline.parts[seam.part]?.name || `part ${seam.part + 1}` : undefined)}</div>)}
        </div></>}
      {prints.length > 0 && <><h2>Fingerprint</h2>
        {prints.slice(0, 3).map((p, i) => <Print key={i} {...p} />)}
        {prints.length > 3 && <Fold title={`${prints.length - 3} more`}>{() => prints.slice(3).map((p, i) => <Print key={i} {...p} />)}</Fold>}</>}
    </section>
  );
}
```
<!-- context:end -->

## Connections
- [[Fold()]] - `calls` [EXTRACTED]
- [[Issues()]] - `calls` [EXTRACTED]
- [[Print()]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[plural()]] - `calls` [EXTRACTED]
- [[seamLine()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_317