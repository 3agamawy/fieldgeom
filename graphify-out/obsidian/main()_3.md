---
source_file: "tools/extract_ref_text.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[extract_ref_text.py]] · [tools/extract_ref_text.py:22](vscode://file/C:/Users/3agamawy/fieldgeom/tools/extract_ref_text.py:22)

```python
def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default="")
    args = ap.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    for pdf in sorted(REFS.glob("*.pdf")):
        if args.only and args.only.lower() not in pdf.name.lower():
            continue
        dest = OUT / (pdf.stem + ".txt")
        if dest.exists() and dest.stat().st_mtime >= pdf.stat().st_mtime:
            continue
        try:
            reader = PdfReader(str(pdf))
            parts = []
            for i, page in enumerate(reader.pages, start=1):
                try:
                    text = page.extract_text() or ""
                except Exception as e:  # noqa: BLE001
                    text = f"[page {i}: extraction failed: {e}]"
                parts.append(f"\n===== page {i} =====\n{text}")
            body = "".join(parts)
            dest.write_text(body, encoding="utf-8", errors="replace")
            title = (reader.metadata.title if reader.metadata else None) or ""
            print(f"{pdf.name}: {len(reader.pages)} pages, {len(body)} chars, title={title!r}")
        except Exception as e:  # noqa: BLE001
            print(f"{pdf.name}: FAILED {type(e).__name__}: {e}")
    return 0
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `indirect_call` [INFERRED]
- [[argparse]] - `calls` [EXTRACTED]
- [[extract_ref_text.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures