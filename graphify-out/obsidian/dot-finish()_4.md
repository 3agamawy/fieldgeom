---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1406"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1406](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1406)

```python
    def finish(self):
        with open(os.path.join(self.directory, 'expected_models.inc'), 'w', newline='\n',
                  encoding='ascii') as f:
            f.write('// Written by tools/gen_step_fixtures.py. Do not edit: change the generator '
                    'and run it again.\n// One entry per test file: what a correct reader holds '
                    'after reading it. Numbers are\n// hexadecimal so that nothing is lost in '
                    'writing them. Each entry is the argument of a\n// macro, so that the reader '
                    'of this file can make one statement of each: as a single\n// initializer '
                    'the table is more than MSVC compiles.\n')
            for block in self.blocks:
                f.write('FG_EXPECTED_FILE(\n%s\n)\n' % block.rstrip(','))
```
<!-- context:end -->

## Connections
- [[Out]] - `method` [EXTRACTED]
- [[main()_6]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data