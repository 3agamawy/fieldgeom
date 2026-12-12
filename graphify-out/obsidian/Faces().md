---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Faces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:128](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:128)

```text
// The faces of a part, or of one place of it.
function Faces({ view, part, instance, chosen, choose, off, setOff }: { view: View; part: number; instance: number; chosen: Choice; choose: (c: Choice) => void } & Switches) {
  const [most, setMost] = useState(200);
  const faces = view.outline.parts[part]!.faces;
  return <ul>
    {faces.slice(0, most).map(([id, kind], face) => (
      <li key={face}><Tick shown={!isOff(off, `${instance}`, face)} what="face" name={`face #${id}`}
        turn={() => setOff(switchMember(off, `${instance}`, faces.map((_, i) => i), face, isOff(off, `${instance}`, face)))} /><button className={chosen.part === part && chosen.face === face && (chosen.instance === undefined || chosen.instance === instance) ? 'row on' : 'row'}
        onClick={() => choose({ part, face, instance })}>#{id} <span className="dim">{kind}</span></button></li>
    ))}
    {faces.length > most && <li><button className="link" onClick={() => setMost(most + 1000)}>{faces.length - most} more faces</button></li>}
  </ul>;
}
```
<!-- context:end -->

## Connections
- [[Places()]] - `calls` [EXTRACTED]
- [[Tick()]] - `calls` [EXTRACTED]
- [[isOff()]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[switchMember()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107