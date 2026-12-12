---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 252"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# faceLines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:77](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:77)

```text
// The numbers of a picked face as lines for the panel (plans/VIEWER_FIXES.md, item 10): its
// surface, its edges and its neighbours. Read only: nothing here names a chamfer or a round.
export function faceLines(f: FaceNumbers): string[] {
  const s = f.surface;
  if (!s) return [];
  const len = (v: number | undefined) => mm(v) + ' mm';
  const axis = s.axis ? `Axis through ${point(s.axis.point)} along ${point(s.axis.direction)}` : '';
  const out: string[] = [];
  switch (s.kind) {
    case 'plane':
      out.push(`Plane through ${point(s.point!)}, facing ${point(s.normal!)}`);
      break;
    case 'cylinder':
      out.push(`Cylinder, radius ${len(s.radius)}, diameter ${len(s.diameter)}`, axis);
      break;
    case 'cone': {
      const ends = s.radii_at_ends ? `, radii ${len(s.radii_at_ends[0])} and ${len(s.radii_at_ends[1])} at its ends` : '';
      out.push(`Cone, half angle ${mm(s.half_angle_degrees)}°${ends}`, axis + (s.apex ? `, apex at ${point(s.apex)}` : ''));
      break;
    }
    case 'sphere':
      out.push(`Sphere, radius ${len(s.radius)}, diameter ${len(s.diameter)}, centre ${point(s.centre!)}`);
      break;
    case 'torus':
      out.push(`Torus, radii ${len(s.major_radius)} and ${len(s.minor_radius)}`, axis);
      break;
    case 'b_spline':
      out.push(`B-spline surface${s.degrees ? `, degrees ${s.degrees[0]} and ${s.degrees[1]}` : ''}` +
        `${s.counts ? `, ${s.counts[0]} by ${s.counts[1]} control points` : ''}${s.rational ? ', with weights' : ''}`);
      break;
    case 'revolution':
      out.push(`Surface of revolution${s.curve ? ` of a ${s.curve}` : ''}`, axis);
      break;
    case 'extrusion':
      out.push(`Extruded${s.curve ? ` ${s.curve}` : ' curve'}${s.direction ? `, along ${point(s.direction)}` : ''}`);
      break;
    default:
      out.push(`A ${s.kind} surface`);
  }
  if (f.edges?.length) {
    out.push('Edges: ' + f.edges.map((e) => {
      // On a design the diameter stands beside the radius: a design states its sizes as diameters.
      const size = e.radius !== undefined ? ` radius ${len(e.radius)}${f.shape ? `, diameter ${len(e.diameter)}` : ''} (${len(e.length)} long)`
        : e.length === undefined ? '' : e.measured_within !== undefined ? ` about ${len(e.length)} long` : ` ${len(e.length)} long`;
      // An edge of a file has its number there. An edge of a design has none.
      return `${e.kind}${e.id ? ` #${e.id}` : ''}${size}`;
    }).join(', '));
  }
  if (f.neighbours?.length) {
    out.push((f.shape ? 'Next to ' : 'Next to faces ') + f.neighbours.map((n) => n.id !== undefined
      ? `#${n.id} (${n.surface})`
      : `the ${n.side || n.surface} face of ${n.name || `${n.kind} ${n.node}`}`).join(', '));
  }
  if (f.placed) out.push("Moved from the part's own frame to the model's");
  return out;
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[len()]] - `contains` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[point()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252