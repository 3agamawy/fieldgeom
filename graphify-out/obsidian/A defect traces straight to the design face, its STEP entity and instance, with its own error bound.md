---
source_file: "docs/interactives/w11-whole-stack.html"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L84"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# A defect traces straight to the design face, its STEP entity and instance, with its own error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]] · [docs/interactives/w11-whole-stack.html:84-90](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w11-whole-stack.html:84)

```html
 $('logR').innerHTML=`Probe returns <b>d = +0.040 ± 0.002 mm, face F5</b> (cylinder of the hole, STEP entity #1234, instance 1).`;$('Rd').classList.add('hit');await sleep(900);
 $('logL').innerHTML='Triangle #48,213 has no link to a CAD face. Someone opens the CAD model and <b>matches it by eye</b>. And ±0.04 is close to the ±0.026 mm conversion error, so is it a real defect?';$('Ld').classList.add('stale');
 $('verdict').innerHTML=`The defect points straight to face F5 on the right.<br><span>On the left the trail ends at a triangle, and the measurement is muddied by the copies' own error. On the right the answer names the design face and carries its own error bound.</span>`;lock(false);}
$('bEdit').onclick=edit;$('bTrace').onclick=trace;$('bReset').onclick=()=>{if(!busy){build();$('logL').innerHTML='';$('logR').innerHTML='';$('verdict').innerHTML='';}};
build();
</script>
</body></html>
```
<!-- context:end -->

## Connections
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [INFERRED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `conceptually_related_to` [INFERRED]
- [[Q5 CMM inspection]] - `conceptually_related_to` [INFERRED]
- [[interactivesw11-whole-stack.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping