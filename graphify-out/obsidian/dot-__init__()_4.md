---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L695"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:695](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:695)

```python
    def __init__(self, title, ap='AP214'):
        self.title, self.ap = title, ap
        self.items = []
        self.next = 10
        self.head = ("ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION(('fieldgeom test model: %s'),'2;1');\n"
                     "FILE_NAME('%s','2026-12-03T00:00:00',('fieldgeom'),('fieldgeom'),"
                     "'gen_step_fixtures.py 1','fieldgeom test generator','');\n"
                     "FILE_SCHEMA(('%s'));\nENDSEC;\nDATA;\n" % (title, title, SCHEMAS[ap][0]))
        app = self.add("APPLICATION_CONTEXT('%s')" % SCHEMAS[ap][1])
        self.add("APPLICATION_PROTOCOL_DEFINITION(%s,#%d)" % (SCHEMAS[ap][2], app))
        if ap == 'AP203':
            self.pctx = self.add("MECHANICAL_CONTEXT('',#%d,'mechanical')" % app)
            self.dctx = self.add("DESIGN_CONTEXT('',#%d,'design')" % app)
        else:
            self.pctx = self.add("PRODUCT_CONTEXT('',#%d,'mechanical')" % app)
            self.dctx = self.add("PRODUCT_DEFINITION_CONTEXT('part definition',#%d,'design')" % app)
```
<!-- context:end -->

## Connections
- [[dot-add()_4]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers