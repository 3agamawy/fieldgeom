---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L268"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# .to_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:268](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:268)

```python
    def to_json(self, root: Shape) -> str:
        """The shape file with `root` as the whole shape: the same bytes on every run."""
        if not isinstance(root, Shape) or root.design is not self:
            raise ShapeError("the root must be a shape of this design")
        out = ["{\n", f'  "schema_version": {SCHEMA_VERSION},\n', '  "units": "mm",\n',
               f'  "root": {root.id},\n']
        rows = [f'{{"id": {p.id}, "name": {_text(p.name)}, "value": {_number(p.value)}}}'
                for p in self._params]
        out.append('  "params": ' + _rows(rows) + ",\n")
        rows = []
        for at, n in enumerate(self._nodes, start=1):
            row = f'{{"id": {at}, "kind": {_text(n["kind"])}'
            if n["name"]:
                row += f', "name": {_text(n["name"])}'
            if n["inputs"]:
                row += ', "inputs": [' + ", ".join(str(i) for i in n["inputs"]) + "]"
            if n["args"]:
                row += ', "args": [' + ", ".join(
                    f'{{"param": {a.id}}}' if isinstance(a, Param) else _number(a)
                    for a in n["args"]) + "]"
            if n["suppressed"]:
                row += ', "suppressed": true'
            rows.append(row + "}")
        out.append('  "nodes": ' + _rows(rows) + "\n}\n")
        return "".join(out)
```
<!-- context:end -->

## Connections
- [[dot-save()]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]
- [[The shape file with `root` as the whole shape the same bytes on every run.]] - `rationale_for` [EXTRACTED]
- [[_number()]] - `calls` [EXTRACTED]
- [[_rows()]] - `calls` [EXTRACTED]
- [[_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377