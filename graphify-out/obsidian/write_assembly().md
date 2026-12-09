---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L1754"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# write_assembly()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1754](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1754)

```python
# ------------------------------------------------------------------------------------ assemblies
def write_assembly(out, fname, mechanism, swapped=False, cycle=False):
    w = Writer(fname[:-4])
    mm, inch = Units(), Units('inch', 'deg')
    plate_s = box_solid('plate', (0.0, 0.0, 0.0), (80.0, 60.0, 8.0))
    bolt_s = cylinder_solid('bolt', (0.0, 0.0, 0.0), 4.0, 20.0)
    pin_s = frustum_solid('pin', (0.0, 0.0, 0.0), 1.5, 2.5, 12.0)
    for s in (plate_s, bolt_s, pin_s):
        check_solid(s, 0)
    plate = Shape(w, 'plate', mm, [plate_s], indirect=True)
    bolt = Shape(w, 'bolt', inch, [bolt_s], indirect=False)
    pin = Shape(w, 'pin', mm, [pin_s], indirect=True)
    pin_set = Shape(w, 'pin_set', mm)
    root = Shape(w, 'plate_assembly', mm)
    tree = {}
    count = [0]

    def place(parent, child, name, o, axis, ref, child_frame=None, geometric_only=False):
        """One occurrence: `child` in `parent`, its frame `child_frame` put onto (o, axis, ref)."""
        count[0] += 1
        if child_frame:
            item_c = w.placement(child_frame[0], child_frame[1], child_frame[2], child.u.len)
            child.items.append(item_c)
            fc = make_frame(tuple(scaled(c, child.u.len) for c in child_frame[0]), child_frame[1],
                            child_frame[2])
        else:
            item_c, fc = child.origin, IDENT
        item_p = w.placement(o, axis, ref, parent.u.len)
        fp = make_frame(tuple(scaled(c, parent.u.len) for c in o), axis, ref)
        # An occurrence is named by its usage where there is one, else by its mapped item.
        named = name + '_usage' if mechanism == 'mapped' and not geometric_only else name
        if parent is not child:
            tree.setdefault(parent.name, []).append((named, child, compose(fp, inverse(fc))))
        if mechanism == 'nauo':
            parent.items.append(item_p)
            nauo = w.add("NEXT_ASSEMBLY_USAGE_OCCURRENCE('%d','%s','',#%d,#%d,$)" %
                         (count[0], name, parent.pd, child.pd))
            pds = w.add("PRODUCT_DEFINITION_SHAPE('Placement','Placement of an item',#%d)" % nauo)
            first, second = (item_c, child.rep), (item_p, parent.rep)
            if swapped and name == 'bolt_2':
                first, second = second, first
            idt = w.add("ITEM_DEFINED_TRANSFORMATION('','',#%d,#%d)" % (first[0], second[0]))
            rr = w.add("(REPRESENTATION_RELATIONSHIP('','',#%d,#%d)"
                       "REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION(#%d)"
                       "SHAPE_REPRESENTATION_RELATIONSHIP())" % (first[1], second[1], idt))
            w.add("CONTEXT_DEPENDENT_SHAPE_REPRESENTATION(#%d,#%d)" % (rr, pds))
        else:
            # The bolt's solid is mapped directly, the other shapes through their representation.
            mapped = child.rep
            rmap = w.add("REPRESENTATION_MAP(#%d,#%d)" % (item_c, mapped))
            mi = w.add("MAPPED_ITEM('%s',#%d,#%d)" % (name, rmap, item_p))
            parent.items.append(mi)
            if not geometric_only:
                nauo = w.add("NEXT_ASSEMBLY_USAGE_OCCURRENCE('%d','%s','',#%d,#%d,$)" %
                             (count[0], name + '_usage', parent.pd, child.pd))
                pds = w.add("PRODUCT_DEFINITION_SHAPE('Placement','Placement of an item',#%d)" %
                            nauo)
                sr = w.add("SHAPE_REPRESENTATION('',(#%d),#%d)" % (mi, parent.ctx))
                w.add("SHAPE_DEFINITION_REPRESENTATION(#%d,#%d)" % (pds, sr))

    c30, s30 = math.cos(math.radians(30.0)), math.sin(math.radians(30.0))
    place(root, plate, 'plate_1', (0.0, 0.0, 0.0), Z, X)
    place(root, bolt, 'bolt_1', (10.0, 10.0, 8.0), Z, X)
    place(root, bolt, 'bolt_2', (70.0, 10.0, 8.0), Z, X, child_frame=((0.0, 0.0, 2.54), Z, Y))
    place(root, bolt, 'bolt_3', (70.0, 50.0, 0.0), neg(Z), X)
    place(root, bolt, 'bolt_4', (10.0, 50.0, 8.0), Z, (c30, s30, 0.0))
    place(root, pin_set, 'pinset_1', (40.0, 30.0, 8.0), Z, Y)
    place(root, pin_set, 'pinset_2', (40.0, 30.0, 0.0), neg(Z), X)
    place(pin_set, pin, 'pin_1', (-5.0, 0.0, 0.0), Z, X, geometric_only=True)
    place(pin_set, pin, 'pin_2', (5.0, 0.0, 0.0), X, Z, geometric_only=True)
    if cycle:
        place(pin_set, pin_set, 'pinset_in_itself', (0.0, 0.0, 30.0), Z, X)
    for sh in (plate, bolt, pin, pin_set, root):
        sh.close()

    occurrences = []

    def expand(shape, path, to_root):
        occurrences.append((path, shape.name if shape.solids else '', to_root))
        for (name, child, t) in tree.get(shape.name, []):
```
*… 7 more lines: [tools/gen_step_fixtures.py:1753-1839](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1753)*
<!-- context:end -->

## Connections
- [[dot-text()_2]] - `calls` [INFERRED]
- [[Shape_3]] - `calls` [EXTRACTED]
- [[Units_1]] - `calls` [EXTRACTED]
- [[Writer_1]] - `calls` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[cylinder_solid()]] - `calls` [EXTRACTED]
- [[expand()]] - `contains` [EXTRACTED]
- [[frustum_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[main()_11]] - `calls` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[place()_2]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers