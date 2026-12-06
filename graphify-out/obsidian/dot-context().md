---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L767"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .context()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:767](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:767)

```python
    def context(self, u, uncertainty=1e-6):
        mm = "(LENGTH_UNIT()NAMED_UNIT(*)SI_UNIT(.MILLI.,.METRE.))"
        if u.length == 'mm':
            lu = self.add(mm)
        elif u.length == 'm':
            lu = self.add("(LENGTH_UNIT()NAMED_UNIT(*)SI_UNIT($,.METRE.))")
        else:
            base = self.add(mm)
            dim = self.add("DIMENSIONAL_EXPONENTS(1.,0.,0.,0.,0.,0.,0.)")
            m = self.add("LENGTH_MEASURE_WITH_UNIT(LENGTH_MEASURE(25.4),#%d)" % base)
            lu = self.add("(CONVERSION_BASED_UNIT('INCH',#%d)LENGTH_UNIT()NAMED_UNIT(#%d))" % (m, dim))
        rad = "(NAMED_UNIT(*)PLANE_ANGLE_UNIT()SI_UNIT($,.RADIAN.))"
        if u.angle == 'rad':
            au = self.add(rad)
        else:
            base = self.add(rad)
            dim = self.add("DIMENSIONAL_EXPONENTS(0.,0.,0.,0.,0.,0.,0.)")
            m = self.add("PLANE_ANGLE_MEASURE_WITH_UNIT(PLANE_ANGLE_MEASURE(%s),#%d)" %
                         (real(u.ang), base))
            au = self.add("(CONVERSION_BASED_UNIT('DEGREE',#%d)NAMED_UNIT(#%d)PLANE_ANGLE_UNIT())" %
                          (m, dim))
        sa = self.add("(NAMED_UNIT(*)SI_UNIT($,.STERADIAN.)SOLID_ANGLE_UNIT())")
        unc = self.add("UNCERTAINTY_MEASURE_WITH_UNIT(LENGTH_MEASURE(%s),#%d,"
                       "'distance_accuracy_value','confusion accuracy')" % (real(uncertainty), lu))
        return self.add(
            "(GEOMETRIC_REPRESENTATION_CONTEXT(3)GLOBAL_UNCERTAINTY_ASSIGNED_CONTEXT((#%d))"
            "GLOBAL_UNIT_ASSIGNED_CONTEXT((#%d,#%d,#%d))"
            "REPRESENTATION_CONTEXT('Context #1','3D Context with UNIT and UNCERTAINTY'))" %
            (unc, lu, au, sa))
```
<!-- context:end -->

## Connections
- [[dot-add()_4]] - `calls` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[real()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers