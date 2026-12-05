---
source_file: "tools/extract_ref_text.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# extract_ref_text.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/extract_ref_text.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/extract_ref_text.py) · 52 lines

Recent commits:

- 2026-12-03 · `5b00f69` · Add reference download and text-extraction helpers

Opening comment:

```python
"""Extract plain text from the local reference PDFs into .cache/refs-text/ (ignored by git).

A reading aid only. The extracted text must never be copied into code or docs.

Usage (from the repository root, with the project .venv):
    .venv/Scripts/python -I tools/extract_ref_text.py [--only NAME_SUBSTRING]
"""
```

> [!abstract]- Full source (52 lines)
> ```python
> """Extract plain text from the local reference PDFs into .cache/refs-text/ (ignored by git).
>
> A reading aid only. The extracted text must never be copied into code or docs.
>
> Usage (from the repository root, with the project .venv):
>     .venv/Scripts/python -I tools/extract_ref_text.py [--only NAME_SUBSTRING]
> """
>
> from __future__ import annotations
>
> import argparse
> import pathlib
> import sys
>
> from pypdf import PdfReader
>
> ROOT = pathlib.Path(__file__).resolve().parent.parent
> REFS = ROOT / "docs" / "refs"
> OUT = ROOT / ".cache" / "refs-text"
>
>
> def main() -> int:
>     ap = argparse.ArgumentParser()
>     ap.add_argument("--only", default="")
>     args = ap.parse_args()
>     OUT.mkdir(parents=True, exist_ok=True)
>     for pdf in sorted(REFS.glob("*.pdf")):
>         if args.only and args.only.lower() not in pdf.name.lower():
>             continue
>         dest = OUT / (pdf.stem + ".txt")
>         if dest.exists() and dest.stat().st_mtime >= pdf.stat().st_mtime:
>             continue
>         try:
>             reader = PdfReader(str(pdf))
>             parts = []
>             for i, page in enumerate(reader.pages, start=1):
>                 try:
>                     text = page.extract_text() or ""
>                 except Exception as e:  # noqa: BLE001
>                     text = f"[page {i}: extraction failed: {e}]"
>                 parts.append(f"\n===== page {i} =====\n{text}")
>             body = "".join(parts)
>             dest.write_text(body, encoding="utf-8", errors="replace")
>             title = (reader.metadata.title if reader.metadata else None) or ""
>             print(f"{pdf.name}: {len(reader.pages)} pages, {len(body)} chars, title={title!r}")
>         except Exception as e:  # noqa: BLE001
>             print(f"{pdf.name}: FAILED {type(e).__name__}: {e}")
>     return 0
>
>
> if __name__ == "__main__":
>     sys.exit(main())
> ```
<!-- context:end -->

## Connections
- [[A project-local .venv holding pypdf, ignored by git]] - `references` [INFERRED]
- [[Extract plain text from the local reference PDFs into .cacherefs-text…]] - `rationale_for` [EXTRACTED]
- [[argparse]] - `imports` [EXTRACTED]
- [[main()_3]] - `contains` [EXTRACTED]
- [[pathlib]] - `imports` [EXTRACTED]
- [[pypdf]] - `imports_from` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures