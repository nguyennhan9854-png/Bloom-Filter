# Report generation

Builds docs/Week1_Report.docx and docs/Week1_Report.pdf from docs/Week1_Report.md (same content).

- build_report.js: Node.js script using the docx package. WebP images are embedded through a temporary PNG copy made at build time (Word does not reliably show WebP); the original evidence files are not changed.
- topdf.py: opens the DOCX in LibreOffice (UNO), updates the table of contents, exports the PDF.

Steps (Linux, Node.js with docx, Python 3 with Pillow, LibreOffice):

```
node tools/report/build_report.js . docs/Week1_Report.docx
python3 tools/report/topdf.py docs/Week1_Report.docx docs/Week1_Report.pdf
```

When the Markdown report changes, rebuild both files so all three versions stay identical in content.
