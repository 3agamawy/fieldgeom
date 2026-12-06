---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Part Writers"
location: "L798"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# PRODUCT ... PRODUCT_DEFINITION_SHAPE. Returns (product definition, its shape).

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:798-808](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:798)

```python
        """PRODUCT ... PRODUCT_DEFINITION_SHAPE. Returns (product definition, its shape)."""
        prod = self.add("PRODUCT('%s','%s','',(#%d))" % (name, name, self.pctx))
        if self.ap == 'AP203':
            form = self.add("PRODUCT_DEFINITION_FORMATION_WITH_SPECIFIED_SOURCE('','',#%d,"
                            ".NOT_KNOWN.)" % prod)
        else:
            form = self.add("PRODUCT_DEFINITION_FORMATION('','',#%d)" % prod)
        pd = self.add("PRODUCT_DEFINITION('design','',#%d,#%d)" % (form, self.dctx))
        pds = self.add("PRODUCT_DEFINITION_SHAPE('','',#%d)" % pd)
        self.add("PRODUCT_RELATED_PRODUCT_CATEGORY('part',$,(#%d))" % prod)
        return pd, pds
```
<!-- context:end -->

## Connections
- [[dot-product()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Part_Writers