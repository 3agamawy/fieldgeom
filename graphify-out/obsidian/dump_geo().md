---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1343"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# dump_geo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1343](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1343)

```python
def dump_geo(g):
    gid, kind, f, params = g
    return '{%d, "%s", %s, %s, %s, %s, {%s, %s}}' % (
        gid, kind, vec3(f[0]), vec3(f[1]), vec3(f[2]), vec3(f[3]), hx(params[0]), hx(params[1]))
```
<!-- context:end -->

## Connections
- [[dump_part()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[hx()]] - `calls` [EXTRACTED]
- [[vec3()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data