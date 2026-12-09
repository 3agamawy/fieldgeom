---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 252"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Places()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:106](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:106)

```text
function Places({ branch, ...rest }: { branch: Branch; view: View; chosen: Choice; choose: (c: Choice) => void }) {
  const { view, chosen, choose } = rest;
  const [most, setMost] = useState(200);
  return <ul>
    {branch.branches.map((b, i) => <li key={'b' + i}><Fold title={b.name || '(no name)'} open={branch.branches.length < 6}>{() => <Places branch={b} {...rest} />}</Fold></li>)}
    {branch.places.slice(0, most).map(({ instance, name }) => {
      const part = view.outline.instances[instance]!.part;
      const on = chosen.instance === instance && chosen.face === undefined;
      return <li key={instance}><Fold className={on ? 'on' : ''} title={<>
        <button className="row" onClick={(e) => { e.preventDefault(); choose({ part, instance }); }}>{name || view.outline.parts[part]!.name || 'part'}</button>
        <span className="dim"> {plural(view.outline.parts[part]!.faces.length, 'face')}</span></>}>
        {() => <Faces part={part} instance={instance} {...rest} />}</Fold></li>;
    })}
    {branch.places.length > most && <li><button className="link" onClick={() => setMost(most + 1000)}>{branch.places.length - most} more</button></li>}
  </ul>;
}
```
<!-- context:end -->

## Connections
- [[Faces()]] - `calls` [EXTRACTED]
- [[Fold()]] - `calls` [EXTRACTED]
- [[Places()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[plural()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252