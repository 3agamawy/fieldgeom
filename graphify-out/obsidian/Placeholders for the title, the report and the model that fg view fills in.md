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
  #left { width: 400px; min-width: 300px; display: flex; flex-direction: column; height: 100%;
          background: var(--panel); border-right: 1px solid var(--line); overflow-wrap: break-word; }
  #side { flex: 1; min-height: 0; overflow-y: auto; overflow-x: hidden; padding: 14px 16px 24px; }
  #stage { position: relative; flex: 1; min-width: 0; }
  canvas { position: absolute; inset: 0; width: 100%; height: 100%; display: block; cursor: grab; }
  h1 { font-size: 16px; margin: 0 0 2px; word-break: break-all; }
  h2 { font-size: 11px; letter-spacing: .08em; text-transform: uppercase; color: var(--dim);
       margin: 18px 0 6px; border-top: 1px solid var(--line); padding-top: 12px; }
  p { margin: 4px 0; }
  .dim { color: var(--dim); }
  .bad { color: var(--bad); } .warn { color: var(--warn); } .good { color: var(--good); }
  table { border-collapse: collapse; width: 100%; }
  td, th { text-align: left; padding: 2px 8px 2px 0; vertical-align: top; }
  th { color: var(--dim); font-weight: 500; white-space: nowrap; }
  td.n { text-align: right; font-variant-numeric: tabular-nums; white-space: nowrap; }
  td.long { overflow-wrap: anywhere; }
  .mono { font-family: Consolas, "Cascadia Mono", monospace; font-size: 12px; }
```
<!-- context:end -->

## Connections
- [[fgview_page.html]] - `references` [EXTRACTED]
- [[view_model_json()]] - `references` [INFERRED]
- [[view_page()]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_76