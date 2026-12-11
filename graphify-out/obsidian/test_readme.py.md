---
source_file: "python/test_readme.py"
type: "code"
community: "Community 32"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# test_readme.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [python/test_readme.py](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_readme.py) · 63 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```python
"""Run by ctest: python test_readme.py <repository>.

Runs the README's own example, as its text stands (docs/specs/STEPS_1_TO_7.md, step #7, mark 91):
the shape file it shows is written to an empty folder, and the Python it shows is run there. Then
the numbers the README's comments promise are checked.
"""
```

> [!abstract]- Full source (63 lines)
> ````python
> """Run by ctest: python test_readme.py <repository>.
>
> Runs the README's own example, as its text stands (docs/specs/STEPS_1_TO_7.md, step #7, mark 91):
> the shape file it shows is written to an empty folder, and the Python it shows is run there. Then
> the numbers the README's comments promise are checked.
> """
>
> import os
> import re
> import sys
> import tempfile
> from pathlib import Path
>
> import numpy as np
>
> import fieldgeom as fg
>
> repository = Path(sys.argv[1])
> readme = (repository / "README.md").read_text(encoding="utf-8")
>
>
> def example(name, language):
>     """The fenced block that follows the marker <!-- readme-example: name -->."""
>     found = re.search(
>         r"<!-- readme-example: " + re.escape(name) + r" -->\s*```" + language + r"\n(.*?)\n```",
>         readme, re.S)
>     assert found, "the README has no example called " + name
>     return found.group(1) + "\n"
>
>
> shape = example("block.shape.json", "json")
> code = example("python", "python")
>
> here = os.getcwd()
> with tempfile.TemporaryDirectory() as folder:
>     os.chdir(folder)
>     try:
>         Path("block.shape.json").write_text(shape, encoding="utf-8", newline="")
>         names = {"__name__": "readme"}
>         exec(compile(code, "README.md", "exec"), names)
>
>         # Load and measure: in the hole, in the material, above the part.
>         assert np.allclose(names["distance"], [5.0, -5.0, 14.0], atol=2e-3), names["distance"]
>         assert (names["bound"] <= 2e-3).all() and names["exact"].all()
>         # Simulate: the tool goes down the hole and stays clear.
>         result = names["result"]
>         assert result.clear(0.5).shape == (1, 1) and result.clear(0.5).all()
>         assert not result.clear(3.0).any(), "a 10 mm hole leaves a 6 mm ball 2 mm, never 3"
>         # Save: the file Python wrote is a shape file the engine reads, with its parameter.
>         saved = Path("plate.shape.json").read_text(encoding="utf-8")
>         assert saved.startswith('{\n  "schema_version": 1,\n')
>         engine = fg.Engine(threads=2)
>         plate = engine.load("plate.shape.json")
>         assert dict(plate.sizes) == {"hole_diameter": 8.0}
>         value, error, _ = engine.distances(plate, [[20, 0, 0], [0, 0, 0]], within=0)
>         assert abs(value[0] - 4) <= error[0] and abs(value[1] + 5) <= error[1], value
>         # The shape file the README shows is the stored example, to the byte.
>         stored = (repository / "tests" / "data" / "shape" / "block_with_hole.shape.json").read_bytes()
>         assert shape.encode("utf-8") == stored, "the README's shape file is not the stored example"
>     finally:
>         os.chdir(here)
> print("[ measured ] the README's shape file and its Python example: loaded, measured, simulated, saved")
> print("ok")
> ````
<!-- context:end -->

## Connections
- [[Run by ctest python test_readme.py repository. Runs the README's own…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `imports` [EXTRACTED]
- [[example()]] - `contains` [EXTRACTED]
- [[numpy]] - `imports` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[pathlib]] - `imports_from` [EXTRACTED]
- [[re]] - `imports` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[tempfile]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32