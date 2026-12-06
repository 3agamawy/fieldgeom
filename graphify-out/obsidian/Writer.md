---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L706"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# Writer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:706](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:706)

```python
class Writer:
    """Collects the instances of one file. One instance per line, so lines are known."""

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

    def add(self, text):
        self.items.append([self.next, text])
        self.next += 1
        return self.next - 1

    def reserve(self):
        return self.add(None)

    def set(self, i, text):
        for item in self.items:
            if item[0] == i:
                item[1] = text
                return
        raise KeyError(i)

    def line_of(self, i):
        first = self.head.count('\n') + 1
        for k, item in enumerate(self.items):
            if item[0] == i:
                return first + k
        raise KeyError(i)

    def data_lines(self):
        return ['#%d=%s;' % (i, t) for (i, t) in self.items]

    def text(self):
        return self.head + '\n'.join(self.data_lines()) + '\nENDSEC;\nEND-ISO-10303-21;\n'

    # -- small entities
    def point(self, p, scale=1.0):
        return self.add("CARTESIAN_POINT('',(%s,%s,%s))" % tuple(real(c / scale) for c in p))

    def direction(self, d):
        return self.add("DIRECTION('',(%s,%s,%s))" % tuple(real(c) for c in d))

    def placement(self, o, axis, ref, scale=1.0, omit=''):
        p = self.point(o, scale)
        a = '$' if omit == 'both' else '#%d' % self.direction(axis)
        r = '$' if omit in ('both', 'ref') else '#%d' % self.direction(ref)
        return self.add("AXIS2_PLACEMENT_3D('',#%d,%s,%s)" % (p, a, r))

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
```
*… 23 more lines: [tools/gen_step_fixtures.py:706-808](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:706)*
<!-- context:end -->

## Connections
- [[dot-__init__()_3]] - `method` [EXTRACTED]
- [[dot-add()_4]] - `method` [EXTRACTED]
- [[dot-context()]] - `method` [EXTRACTED]
- [[dot-data_lines()]] - `method` [EXTRACTED]
- [[dot-direction()]] - `method` [EXTRACTED]
- [[dot-line_of()]] - `method` [EXTRACTED]
- [[dot-placement()]] - `method` [EXTRACTED]
- [[dot-point()]] - `method` [EXTRACTED]
- [[dot-product()]] - `method` [EXTRACTED]
- [[dot-reserve()]] - `method` [EXTRACTED]
- [[dot-set()]] - `method` [EXTRACTED]
- [[dot-text()_2]] - `method` [EXTRACTED]
- [[Collects the instances of one file. One instance per line, so lines are known.]] - `rationale_for` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[single()]] - `calls` [EXTRACTED]
- [[single_unbalanced()]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers