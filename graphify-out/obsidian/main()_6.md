---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1450"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1450](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1450)

```python
def main(argv):
    if len(argv) != 2:
        sys.exit('usage: gen_step_fixtures.py <output directory>')
    os.makedirs(argv[1], exist_ok=True)
    out = Out(argv[1])
    write_parts(out)
    write_assembly(out, 'assembly_nauo.stp', 'nauo')
    write_assembly(out, 'assembly_mapped.stp', 'mapped')
    write_assembly(out, 'assembly_swapped.stp', 'nauo', swapped=True)
    write_assembly(out, 'assembly_cycle.stp', 'nauo', cycle=True)
    out.finish()
    print('%d files written to %s' % (out.count, argv[1]))
```
<!-- context:end -->

## Connections
- [[dot-finish()_1]] - `calls` [INFERRED]
- [[Out]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[os]] - `calls` [EXTRACTED]
- [[sys]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions