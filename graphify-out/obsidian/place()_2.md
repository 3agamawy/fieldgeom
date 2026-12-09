---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L1770"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1770](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1770)

```python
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
```
<!-- context:end -->

## Connections
- [[compose()_1]] - `calls` [EXTRACTED]
- [[inverse()_1]] - `calls` [EXTRACTED]
- [[make_frame()_1]] - `calls` [EXTRACTED]
- [[scaled()]] - `calls` [EXTRACTED]
- [[write_assembly()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers