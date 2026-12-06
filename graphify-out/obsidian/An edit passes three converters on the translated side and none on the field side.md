---
source_file: "docs/interactives/w11-whole-stack.html"
type: "rationale"
community: "Product Readiness and Identity"
location: "L79"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# An edit passes three converters on the translated side and none on the field side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]] · [docs/interactives/w11-whole-stack.html:79-90](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w11-whole-stack.html:79)

```html
 $('verdict').innerHTML=`An edit flows through 3 converters on the left and 0 on the right.<br><span>On the left every downstream copy went stale and had to be regenerated. On the right there is only one copy to change.</span>`;lock(false);}
async function trace(){if(busy)return;lock(true);build();$('verdict').innerHTML='';
 $('Li').classList.add('hit');$('Ri').classList.add('hit');
 $('logL').innerHTML='Scan point is <b>+0.04 mm</b> off nominal…';$('logR').innerHTML='Scan point is <b>+0.04 mm</b> off nominal…';await sleep(700);
 $('logL').innerHTML='Nearest nominal is <b>triangle #48,213</b> of the inspection STL…';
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
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `conceptually_related_to` [INFERRED]
- [[interactivesw11-whole-stack.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity