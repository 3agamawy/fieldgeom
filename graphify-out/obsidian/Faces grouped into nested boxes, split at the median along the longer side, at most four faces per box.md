---
source_file: "docs/interactives/w04-bvh.html"
type: "concept"
community: "Exchange-File Records"
location: "L30"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw04-bvh.html|docs/interactives/w04-bvh.html]] · [docs/interactives/w04-bvh.html:30-33](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w04-bvh.html:30)

```html
function build(list,depth){const bb=bbOf(list);const node={bb,depth,id:nodes.length};nodes.push(node);
 if(list.length<=4){node.faces=list;return node;}
 const ax=(bb[2]-bb[0])>=(bb[3]-bb[1])?0:1;list.sort((p,q)=>p.c[ax]-q.c[ax]);const m=list.length>>1;
 node.kids=[build(list.slice(0,m),depth+1),build(list.slice(m),depth+1)];return node;}
```
<!-- context:end -->

## Connections
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `semantically_similar_to` [INFERRED]
- [[interactivesw04-bvh.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Exchange-File_Records