// Builds a weekly report DOCX from its Markdown file (same content, Word layout).
// Usage: node build_report.js <project root> <output.docx> [report.md, default docs/Week1_Report.md]
const fs = require("fs");
const path = require("path");
const {
  Document, Packer, Paragraph, TextRun, HeadingLevel, AlignmentType, ImageRun,
  TableOfContents, Footer, Header, PageNumber, PageBreak, LevelFormat, BorderStyle,
  Table, TableRow, TableCell, WidthType, ShadingType,
} = require("docx");

const ROOT = process.argv[2];
const OUT = process.argv[3];
const SOURCE = process.argv[4] || "docs/Week1_Report.md";
const md = fs.readFileSync(path.join(ROOT, SOURCE), "utf8").split("\n");
const WEEK2 = SOURCE.includes("Week2");
const WEEK3 = SOURCE.includes("Week3");
const WEEK4 = SOURCE.includes("Week4");
const FINAL = SOURCE.includes("Final_Report");
const REPORT = FINAL
  ? { title: "Final Report", date: "2026-12-26", note: "Generated from docs/Final_Report.md. AI-assisted work; see the AI disclosure section." }
  : WEEK4
  ? { title: "Week 4 Report", date: "2026-12-26", note: "Generated from docs/Week4_Report.md. AI-assisted work; see the AI section." }
  : WEEK3
  ? { title: "Week 3 Report", date: "2026-12-22", note: "Generated from docs/Week3_Report.md. AI-assisted work; see the AI section." }
  : WEEK2
  ? { title: "Week 2 Report", date: "2026-12-15", note: "Generated from docs/Week2_Report.md. AI-assisted work; see Section 27." }
  : { title: "Week 1 Report (Final)", date: "2026-12-07", note: "Generated from docs/Week1_Report.md. AI-assisted work; see Section 21." };
const HEADER = FINAL ? "Bloom Filter - Final Report" : WEEK4 ? "Bloom Filter - Week 4 Report" : WEEK3 ? "Bloom Filter - Week 3 Report" : WEEK2 ? "Bloom Filter - Week 2 Report" : "Bloom Filter - Week 1 Report";
const sizeOf = (f) => JSON.parse(require("child_process").execSync(
  `python3 -c "from PIL import Image;import json,sys;print(json.dumps(Image.open(sys.argv[1]).size))" "${f}"`).toString());

const FONT = "Arial";
const TEXT_WIDTH = 9525; // A4 width minus margins, in DXA

// Column widths follow the longest text in each column; widths sum to the text width.
function buildTable(rows) {
  const cols = rows[0].length;
  // Data cells keep their numbers on one line; a header may wrap at spaces, so only its longest word counts.
  const longest = rows[0].map((h) => Math.max(...h.split(" ").map((w) => w.length), 3) + 2);
  for (const r of rows.slice(1)) r.forEach((c, j) => { longest[j] = Math.max(longest[j], Math.min(c.length, 34) + 2); });
  const total = longest.reduce((a, b) => a + b, 0);
  const widths = longest.map((l) => Math.floor(TEXT_WIDTH * l / total));
  const size = cols > 7 ? 14 : cols > 4 ? 16 : 18;
  // In narrow tables a column must fit its longest header word in bold (about 0.6 em per letter plus padding).
  const minimum = rows[0].map((h) => Math.max(...h.split(" ").map((w) => w.length), 3) * size * 6 + 240);
  for (let j = 0; cols <= 5 && j < cols; j++) {
    const extra = minimum[j] - widths[j];
    if (extra > 0) {
      const widest = widths.indexOf(Math.max(...widths));
      widths[j] += extra;
      widths[widest] -= extra;
    }
  }
  widths[cols - 1] += TEXT_WIDTH - widths.reduce((a, b) => a + b, 0);
  const border = { style: BorderStyle.SINGLE, size: 4, color: "BFBFBF" };
  const borders = { top: border, bottom: border, left: border, right: border };
  return new Table({
    width: { size: TEXT_WIDTH, type: WidthType.DXA },
    columnWidths: widths,
    rows: rows.map((r, ri) => new TableRow({ tableHeader: ri === 0, children: r.map((c, j) => new TableCell({
      width: { size: widths[j], type: WidthType.DXA }, borders,
      shading: ri === 0 ? { type: ShadingType.CLEAR, fill: "DCE3F0", color: "auto" } : undefined,
      margins: { top: 40, bottom: 40, left: 70, right: 70 },
      children: [new Paragraph({ children: runs(c, { size, bold: ri === 0 }) })] })) })),
  });
}
const MONO = "Consolas";

// Inline markdown: **bold**, *italic*, `code`, [text](url)
function runs(text, base = {}) {
  const out = [];
  text = text.replace(/\[([^\]]+)\]\(([^)]+)\)/g, "$1");
  const re = /(\*\*[^*]+\*\*|`[^`]+`|\*[^*]+\*)/g;
  let last = 0, m;
  while ((m = re.exec(text)) !== null) {
    if (m.index > last) out.push(new TextRun({ text: text.slice(last, m.index), ...base }));
    const t = m[0];
    if (t.startsWith("**")) out.push(new TextRun({ text: t.slice(2, -2), bold: true, ...base }));
    else if (t.startsWith("`")) out.push(new TextRun({ text: t.slice(1, -1), font: MONO, ...base }));
    else out.push(new TextRun({ text: t.slice(1, -1), italics: true, ...base }));
    last = m.index + t.length;
  }
  if (last < text.length) out.push(new TextRun({ text: text.slice(last), ...base }));
  return out;
}

const children = [];
// Cover page
const cover = [
  ["Data Structures and Algorithms (DASA240179E_01FIE)", 22, false],
  ["", 22, false],
  ["Bloom Filter for Approximate Membership", 44, true],
  [REPORT.title, 30, true],
  ["", 22, false],
  ["Lecturer: Huynh Xuan Phung", 24, false],
  ["Nguyen Trong Nhan - Student ID: 25110047", 24, false],
  ["Phan Van Hai Luan - Student ID: 25110040", 24, false],
  ["", 22, false],
  ["Date: " + REPORT.date, 22, false],
  [REPORT.note, 18, false],
];
children.push(new Paragraph({ spacing: { before: 1800 } }));
for (const [t, size, bold] of cover) {
  children.push(new Paragraph({ alignment: AlignmentType.CENTER, spacing: { after: 160 },
    children: [new TextRun({ text: t, size, bold, font: FONT })] }));
}
children.push(new Paragraph({ children: [new PageBreak()] }));
children.push(new Paragraph({ spacing: { after: 200 }, children: [new TextRun({ text: "Contents", bold: true, size: 30, color: "1F3864", font: FONT })] }));
children.push(new TableOfContents("Contents", { hyperlink: true, headingStyleRange: "1-2" }));
children.push(new Paragraph({ children: [new PageBreak()] }));

let i = 0;
let inCode = false, code = [];
let pendingImage = null;
// Skip the markdown title line (cover replaces it)
while (i < md.length && !md[i].startsWith("# ")) i++;
i++;
for (; i < md.length; i++) {
  const line = md[i];
  if (line.startsWith("```")) {
    if (inCode) {
      for (const c of code) {
        children.push(new Paragraph({ spacing: { after: 0 }, shading: { type: "clear", fill: "F2F2F2" },
          children: [new TextRun({ text: c === "" ? " " : c, font: MONO, size: 18 })] }));
      }
      children.push(new Paragraph({ spacing: { after: 120 } }));
      code = []; inCode = false;
    } else inCode = true;
    continue;
  }
  if (inCode) { code.push(line); continue; }
  if (line.startsWith("|")) { // Markdown table: collect all rows, skip the |---| line
    const rows = [];
    while (i < md.length && md[i].startsWith("|")) {
      const cells = md[i].trim().replace(/^\|/, "").replace(/\|$/, "").split("|").map((c) => c.trim());
      if (!cells.every((c) => /^:?-+:?$/.test(c))) rows.push(cells);
      i++;
    }
    i--;
    children.push(buildTable(rows));
    children.push(new Paragraph({ spacing: { after: 120 } }));
    continue;
  }
  if (line.trim() === "") continue;
  let m;
  if ((m = line.match(/^## (.*)/))) {
    children.push(new Paragraph({ heading: HeadingLevel.HEADING_1, children: [new TextRun(m[1])] }));
  } else if ((m = line.match(/^### (.*)/))) {
    children.push(new Paragraph({ heading: HeadingLevel.HEADING_2, children: [new TextRun(m[1])] }));
  } else if ((m = line.match(/^!\[[^\]]*\]\(([^)]+)\)/))) {
    let file = path.join(ROOT, "docs", m[1]);
    let type = path.extname(file).slice(1).toLowerCase();
    if (type === "webp") { // Word does not reliably show WebP: embed a temporary PNG copy
      const png = path.join(require("os").tmpdir(), path.basename(file, ".webp") + ".png");
      require("child_process").execSync(`python3 -c "from PIL import Image;import sys;Image.open(sys.argv[1]).save(sys.argv[2])" "${file}" "${png}"`);
      file = png; type = "png";
    }
    if (fs.statSync(file).size > 1500000) { // Large photo: embed a smaller JPEG copy; the evidence file stays unchanged
      const jpg = path.join(require("os").tmpdir(), path.basename(file, path.extname(file)) + "_docx.jpg");
      require("child_process").execSync(`python3 -c "from PIL import Image;import sys;im=Image.open(sys.argv[1]).convert('RGB');im.thumbnail((1600,1600));im.save(sys.argv[2],quality=85)" "${file}" "${jpg}"`);
      file = jpg; type = "jpg";
    }
    const [w, h] = sizeOf(file);
    const maxW = 600, maxH = 690; // pixels; fits A4 text area with caption
    const s = Math.min(maxW / w, maxH / h, 1.2);
    children.push(new Paragraph({ alignment: AlignmentType.CENTER, keepNext: true, spacing: { before: 120, after: 60 },
      children: [new ImageRun({ type, data: fs.readFileSync(file),
        transformation: { width: Math.round(w * s), height: Math.round(h * s) },
        altText: { title: path.basename(file), description: path.basename(file), name: path.basename(file) } })] }));
  } else if ((m = line.match(/^\*(Figure .*)\*$/))) {
    children.push(new Paragraph({ alignment: AlignmentType.CENTER, spacing: { after: 200 },
      children: runs(m[1], { italics: true, size: 20 }) }));
  } else if ((m = line.match(/^- \[( |x)\] (.*)/))) {
    children.push(new Paragraph({ numbering: { reference: "bullets", level: 0 },
      children: [new TextRun({ text: m[1] === "x" ? "[done] " : "[ ] ", font: MONO }), ...runs(m[2])] }));
  } else if ((m = line.match(/^(\s*)- (.*)/))) {
    const level = Math.min(Math.floor(m[1].length / 2), 1);
    children.push(new Paragraph({ numbering: { reference: "bullets", level }, children: runs(m[2]) }));
  } else if ((m = line.match(/^(\s*)(\d+)\. (.*)/))) {
    children.push(new Paragraph({ indent: { left: 360, hanging: 360 }, spacing: { after: 80 },
      children: [new TextRun({ text: m[2] + ". " }), ...runs(m[3])] }));
  } else {
    children.push(new Paragraph({ spacing: { after: 120 }, children: runs(line) }));
  }
}

const doc = new Document({
  creator: "Bloom Filter team (AI-assisted)",
  features: { updateFields: true },
  title: HEADER.replace("Bloom Filter - ", "") + " - Bloom Filter for Approximate Membership",
  styles: {
    default: { document: { run: { font: FONT, size: 22 } } },
    paragraphStyles: [
      { id: "Heading1", name: "Heading 1", basedOn: "Normal", next: "Normal", quickFormat: true,
        run: { font: FONT, size: 30, bold: true, color: "1F3864" },
        paragraph: { spacing: { before: 320, after: 140 }, keepNext: true, outlineLevel: 0,
          border: { bottom: { style: BorderStyle.SINGLE, size: 6, color: "1F3864", space: 2 } } } },
      { id: "Heading2", name: "Heading 2", basedOn: "Normal", next: "Normal", quickFormat: true,
        run: { font: FONT, size: 25, bold: true, color: "2E5496" },
        paragraph: { spacing: { before: 240, after: 100 }, keepNext: true, outlineLevel: 1 } },
    ],
  },
  numbering: { config: [{ reference: "bullets", levels: [
    { level: 0, format: LevelFormat.BULLET, text: (FINAL || WEEK4) ? "-" : "•", alignment: AlignmentType.LEFT,
      style: { paragraph: { indent: { left: 540, hanging: 270 }, spacing: { after: 60 } } } },
    { level: 1, format: LevelFormat.BULLET, text: (FINAL || WEEK4) ? "-" : "◦", alignment: AlignmentType.LEFT,
      style: { paragraph: { indent: { left: 1080, hanging: 270 }, spacing: { after: 60 } } } },
  ] }] },
  sections: [{
    properties: { page: { size: { width: 11906, height: 16838 },
      margin: { top: 1134, bottom: 1134, left: 1247, right: 1134 } }, titlePage: true },
    headers: { default: new Header({ children: [new Paragraph({ alignment: AlignmentType.RIGHT,
      children: [new TextRun({ text: HEADER, size: 18, color: "808080" })] })] }) },
    footers: { default: new Footer({ children: [new Paragraph({ alignment: AlignmentType.CENTER,
      children: [new TextRun({ children: ["Page ", PageNumber.CURRENT, " of ", PageNumber.TOTAL_PAGES], size: 18 })] })] }) },
    children,
  }],
});
Packer.toBuffer(doc).then((b) => { fs.writeFileSync(OUT, b); console.log("written", OUT); });
