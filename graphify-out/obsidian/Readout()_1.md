---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Readout()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:132](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:132)

```text
// Three groups: where the place is and how far from the surface, what lies there with its
// record, and that face in numbers. (The owner's word of 2026-12-11: the step from the spot
// before belongs with the place and the distance, and the groups fold.)
function Readout({ spot, stale }: { spot: Spot; stale: boolean }) {
  const s = spot.sample;
  const step = spot.from && (s.point.map((x, i) => x - spot.from![i]!) as Vec);
  const onSurface = spot.what === 'On the surface' && spot.within !== undefined;
  const distance = onSurface ? '0' : s.value === null ? 'not known' : `${mm(s.value, 9)} mm ${s.side}`;
  const sizes = spot.numbers ? sizeLines(spot.numbers) : [];
  const lines = spot.numbers ? faceLines(spot.numbers) : [];
  const curved = SHOWN.curvature && spot.curvature;
  const faceName = s.face ? `#${s.face.entity} ${s.face.surface}` : s.node ? s.node.name || s.node.kind : s.part ?? '';
  return (
    <div id="readout">
      <div className="what">{spot.what}</div>
      {stale && <div className="warn stale" id="spot-stale">Asked before the last change: click again.</div>}
      <Fold id="place" title="Place and distance" brief={`${distance}, ${s.status}`}>
        <tr><th>Place, mm</th><td className="mono">{point(s.point)}</td></tr>
        <tr><th>Distance to the surface</th>
          {onSurface
            ? <td><span className="mono">0</span>, to within <span className="mono">{bound(spot.within!)}</span></td>
            : <td><span className="mono">{s.value === null ? 'not known' : mm(s.value, 9) + ' mm'}</span> {s.side}</td>}</tr>
        <tr><th>Error bound</th><td className="mono">{bound(s.error_bound)}</td></tr>
        <tr><th>Status</th><td className={s.status === 'certified' ? 'good' : 'warn'}>{s.status}</td></tr>
        {!spot.certain && <tr><th /><td className="warn">On the way here the ray passed a region where nothing is certain.</td></tr>}
        {step && <tr id="from-before"><th>From the spot before</th>
          <td className="mono">{mm(Math.hypot(...step))} mm<div className="dim">{point(step)}</div></td></tr>}
        {s.closest && <tr><th>Nearest surface point</th><td className="mono">{point(s.closest)}</td></tr>}
      </Fold>
      {(s.face || s.part || s.node || s.feature || sizes.length > 0 || spot.record) && <Fold id="face" title={spot.what === 'On the surface' ? 'What is there' : 'What is nearest'} brief={faceName}>
        {s.face && <tr><th>{spot.what === 'On the surface' ? 'Face' : 'Nearest face'}</th>
          <td>#{s.face.entity} {s.face.surface}{s.face.name && ` “${s.face.name}”`}</td></tr>}
        {s.part && <tr><th>Part</th><td>{s.part}{s.occurrence && <span className="dim"> at {s.occurrence}</span>}</td></tr>}
        {s.node && <tr><th>Made by</th><td>{s.node.name || s.node.kind} <span className="dim">({s.node.kind}, node {s.node.id})</span></td></tr>}
        {s.feature && <tr><th>Feature</th><td>{s.feature.name || s.feature.kind} {s.feature.role}</td></tr>}
        {sizes.length > 0 && <tr><th>Sizes</th>
          <td id="shape-sizes">{sizes.map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
        {spot.record && <tr><th>Record</th>
          <td id="record" className="mono">{recordLines(spot.record).map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
      </Fold>}
      {(lines.length > 0 || curved) && <Fold id="numbers" title="The face in numbers" brief={lines[0]}>
        {lines.length > 0 && <tr><th>{spot.numbers!.shape ? 'The face, on the part' : 'The face'}</th>
          <td id="face-numbers">{lines.map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
        {curved && <tr><th>Curvature</th>
          <td id="curvature">{curvatureLines(spot.curvature!).map((line, i) => <div key={i} className={i ? 'dim' : ''}>{line}</div>)}</td></tr>}
      </Fold>}
    </div>
  );
}
```
<!-- context:end -->

## Connections
- [[Fold()_1]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[bound()]] - `calls` [EXTRACTED]
- [[curvatureLines()]] - `calls` [EXTRACTED]
- [[faceLines()]] - `calls` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[point()_1]] - `calls` [EXTRACTED]
- [[recordLines()]] - `calls` [EXTRACTED]
- [[sizeLines()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252