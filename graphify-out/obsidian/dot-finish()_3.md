---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 57"
location: "L1119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1119](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1119)

```python
    def finish(self):
        with open(os.path.join(self.directory, 'expected_models.inc'), 'w', newline='\n',
                  encoding='ascii') as f:
            f.write('// Written by tools/gen_step_fixtures.py. Do not edit: change the generator '
                    'and run it again.\n// One entry per test file: what a correct reader holds '
                    'after reading it. Numbers are\n// hexadecimal so that nothing is lost in '
                    'writing them.\n')
            f.write('\n'.join(self.blocks))
            f.write('\n')
```
<!-- context:end -->

## Connections
- [[Out]] - `method` [EXTRACTED]
- [[main()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_57