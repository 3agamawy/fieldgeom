---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L293"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# shell_stats()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:293](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:293)

```python
def shell_stats(s, faces):
    """Counts and defects of one shell, found here without reference to the C++ reader."""
    uses = {}
    verts, loops, open_loops = set(), 0, 0
    parent = {f: f for f in faces}

    def find(a):
        while parent[a] != a:
            a = parent[a]
        return a

    first_face = {}
    for f in faces:
        for loop in s.faces[f][2]:
            loops += 1
            if loop[0] == 'v':
                verts.add(loop[1])
                continue
            for ce in loop:
                uses.setdefault(ce[0], []).append(ce[1])
                a, b = s.ends(ce)
                verts.update((a, b))
                if ce[0] in first_face:
                    parent[find(f)] = find(first_face[ce[0]])
                else:
                    first_face[ce[0]] = f
            if any(s.ends(loop[k])[1] != s.ends(loop[(k + 1) % len(loop)])[0]
                   for k in range(len(loop))):
                open_loops += 1
    boundary = sum(1 for u in uses.values() if len(u) == 1)
    nonmanifold = sum(1 for u in uses.values() if len(u) > 2)
    misoriented = sum(1 for u in uses.values() if len(u) == 2 and u[0] == u[1])
    comps = len({find(f) for f in faces})
    closed = not (open_loops or boundary or nonmanifold or misoriented)
    chi = len(verts) - len(uses) + 2 * len(faces) - loops
    genus = -1
    if closed and (2 * comps - chi) % 2 == 0 and 2 * comps - chi >= 0:
        genus = (2 * comps - chi) // 2
    return dict(v=len(verts), e=len(uses), f=len(faces), l=loops, open_loops=open_loops,
                boundary=boundary, nonmanifold=nonmanifold, misoriented=misoriented,
                closed=closed, genus=genus)
```
<!-- context:end -->

## Connections
- [[Counts and defects of one shell, found here without reference to the C++ reader.]] - `rationale_for` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[find()]] - `contains` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission