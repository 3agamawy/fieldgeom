---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 76"
location: "L6"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_76
---

# Placeholders for the title, the report and the model that fg view fills in

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:6-30](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:6)

```html
<title><!--FG_TITLE--> - fieldgeom view</title>
<style>
  :root { --bg: #14171c; --panel: #1c2027; --line: #2c323c; --text: #dfe3ea; --dim: #8e97a6;
          --accent: #6cb6ff; --bad: #ff6b6b; --warn: #f2c14e; --good: #63d297; }
  * { box-sizing: border-box; }
  html, body { height: 100%; margin: 0; background: var(--bg); color: var(--text);
               font: 13px/1.45 "Segoe UI", system-ui, sans-serif; }
  #app { display: flex; height: 100%; }
  /* The left column scrolls as one piece: nothing in it is ever covered by another panel. */
  #left { width: 400px; min-width: 300px; height: 100%; overflow-y: auto; overflow-x: hidden;
          background: var(--panel); border-right: 1px solid var(--line); overflow-wrap: break-word;
          scrollbar-color: #566173 transparent; }
  #head { padding: 14px 16px 12px; }
  #side { padding: 0 16px 24px; }
  #side > h2:first-child { border-top: 0; margin-top: 4px; }
  #stage { position: relative; flex: 1; min-width: 0; }
  canvas { position: absolute; inset: 0; width: 100%; height: 100%; display: block; cursor: grab;
           touch-action: none; }
  h1 { font-size: 16px; margin: 0 0 2px; word-break: break-all; }
  h2 { font-size: 11px; letter-spacing: .08em; text-transform: uppercase; color: var(--dim);
       margin: 18px 0 6px; border-top: 1px solid var(--line); padding-top: 12px; }
  p { margin: 4px 0; }
  .dim { color: var(--dim); }
  .bad { color: var(--bad); } .warn { color: var(--warn); } .good { color: var(--good); }
  table { border-collapse: collapse; width: 100%; }
```
<!-- context:end -->

## Connections
- [[fgview_page.html]] - `references` [EXTRACTED]
- [[view_model_json()]] - `references` [INFERRED]
- [[view_page()]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_76