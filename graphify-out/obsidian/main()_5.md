---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1850"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1850](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1850)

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
- [[dot-finish()_3]] - `calls` [INFERRED]
- [[Out]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[os]] - `calls` [EXTRACTED]
- [[sys]] - `calls` [EXTRACTED]
- [[write_assembly()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data