---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1063"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1063](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1063)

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
- [[main()_6]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions