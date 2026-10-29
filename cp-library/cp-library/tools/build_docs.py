#!/usr/bin/env python3
"""Build one HTML guide per topic (next to its .cpp) plus index.html at the repo root.

Source of each guide: docs_src/<topic>.md, where <topic> is the folder name of the snippet.
Front matter:  title, level, summary, file (optional, defaults to <topic>.cpp)
The full snippet source is embedded automatically at the end of every page.
Usage: python3 tools/build_docs.py
"""
import html
import os
import re
import sys

import markdown

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "docs_src")

SECTIONS = [
    ("00_setup", "Setup: template, fast I/O, STL"),
    ("01_basics", "Basics"),
    ("02_data_structures", "Data structures"),
    ("03_trees", "Trees"),
    ("04_graphs", "Graphs"),
    ("05_math", "Math"),
    ("06_strings", "Strings"),
    ("07_dp", "Dynamic programming"),
    ("08_geometry", "Geometry"),
]
LEVELS = ["Newbie", "Pupil", "Specialist", "Expert", "Candidate Master", "Master", "Grandmaster", "LGM"]
LEVEL_COLORS = {
    "Newbie": "#8a8a8a", "Pupil": "#3a9b3a", "Specialist": "#03a89e", "Expert": "#3d6bd6",
    "Candidate Master": "#a24ccf", "Master": "#e08a00", "Grandmaster": "#e03c3c", "LGM": "#b3141e",
}

CSS = r"""
:root{--bg:#fbfaf7;--fg:#1d1d1f;--muted:#5d5d66;--card:#ffffff;--line:#e4e1da;--accent:#2f5bd3;--accent-soft:#e8eefc;
--code-bg:#f4f2ee;--warn:#fff6e0;--warn-line:#e7c66b;--ok:#e9f7ef;--ok-line:#7cc49a}
@media (prefers-color-scheme: dark){:root:not([data-theme="light"]){--bg:#15161a;--fg:#e8e8ea;--muted:#a3a3ad;--card:#1d1f24;--line:#30323a;
--accent:#8aa8ff;--accent-soft:#232c45;--code-bg:#202228;--warn:#2d2717;--warn-line:#7a6526;--ok:#17291f;--ok-line:#2f6b47}}
:root[data-theme="dark"]{--bg:#15161a;--fg:#e8e8ea;--muted:#a3a3ad;--card:#1d1f24;--line:#30323a;--accent:#8aa8ff;--accent-soft:#232c45;
--code-bg:#202228;--warn:#2d2717;--warn-line:#7a6526;--ok:#17291f;--ok-line:#2f6b47}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);font:16.5px/1.65 "Source Serif 4",Georgia,serif}
header.top{border-bottom:1px solid var(--line);background:var(--card)}
header.top .in{max-width:880px;margin:0 auto;padding:12px 16px;display:flex;gap:12px;align-items:center;flex-wrap:wrap;
font:14px/1.4 "Inter",system-ui,sans-serif}
header.top a{color:var(--accent);text-decoration:none}
main{max-width:880px;margin:0 auto;padding:24px 16px 80px}
h1,h2,h3,h4{font-family:"Inter",system-ui,sans-serif;line-height:1.25;letter-spacing:-.01em}
h1{font-size:2rem;margin:.2em 0 .1em}
h2{font-size:1.4rem;margin-top:2.2em;padding-top:.6em;border-top:2px solid var(--line)}
h3{font-size:1.1rem;margin-top:1.6em}
.lede{color:var(--muted);font-size:1.08rem;margin:.2em 0 1.2em}
.badge{display:inline-block;font:600 12px/1 "Inter",system-ui,sans-serif;color:#fff;padding:5px 9px;border-radius:999px;vertical-align:middle}
.path{font:13px/1.4 "JetBrains Mono",ui-monospace,monospace;color:var(--muted);overflow-wrap:anywhere}
a{color:var(--accent)}
code{font:0.88em "JetBrains Mono",ui-monospace,Menlo,monospace;background:var(--code-bg);padding:.1em .35em;border-radius:4px}
pre{background:var(--code-bg);border:1px solid var(--line);border-radius:8px;padding:14px 16px;overflow-x:auto;line-height:1.5;font-size:14px}
pre code{background:none;padding:0;font-size:inherit}
table{border-collapse:collapse;width:100%;margin:1em 0;font-size:.95rem;display:block;overflow-x:auto}
th,td{border:1px solid var(--line);padding:7px 10px;text-align:left;vertical-align:top}
th{background:var(--accent-soft);font-family:"Inter",system-ui,sans-serif;font-size:.88rem}
blockquote{margin:1em 0;padding:.6em 1em;border-left:4px solid var(--warn-line);background:var(--warn);border-radius:0 6px 6px 0}
blockquote p{margin:.3em 0}
.part{font:700 12px/1 "Inter",system-ui,sans-serif;letter-spacing:.08em;text-transform:uppercase;color:var(--accent);display:block;margin-bottom:6px}
details.code{margin-top:1em;border:1px solid var(--line);border-radius:8px;background:var(--card)}
details.code summary{cursor:pointer;padding:10px 14px;font:600 14px "Inter",system-ui,sans-serif}
details.code pre{margin:0;border:none;border-top:1px solid var(--line);border-radius:0 0 8px 8px}
.copy{float:right;font:600 12px "Inter",system-ui,sans-serif;border:1px solid var(--line);background:var(--card);color:var(--fg);
border-radius:6px;padding:4px 10px;cursor:pointer;margin:-2px 0 0 8px}
nav.pn{display:flex;justify-content:space-between;gap:12px;margin-top:3em;font:14px "Inter",system-ui,sans-serif;flex-wrap:wrap}
nav.pn a{text-decoration:none}
svg text{font-family:"Inter",system-ui,sans-serif}
.figure{margin:1.2em 0;text-align:center}
.figure svg{max-width:100%;height:auto}
.figure figcaption{font-size:.9rem;color:var(--muted)}
ul.problems li{margin:.35em 0}
.example{margin:1em 0}.example pre{margin:0}
.paste{font:600 13px "Inter",system-ui,sans-serif;color:var(--muted);margin:0 0 6px}
.io{display:inline-block;vertical-align:top;margin:0 12px 12px 0;min-width:160px}
.io pre{margin:0;padding:10px 14px}
.io-label{display:block;font:700 11px "Inter",system-ui,sans-serif;letter-spacing:.06em;text-transform:uppercase;color:var(--accent);margin-bottom:4px}
h3{border-left:3px solid var(--accent);padding-left:10px}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(250px,1fr));gap:12px;margin:1em 0 2em}
.card{display:block;background:var(--card);border:1px solid var(--line);border-radius:10px;padding:12px 14px;text-decoration:none;color:var(--fg)}
.card:hover{border-color:var(--accent)}
.card b{font-family:"Inter",system-ui,sans-serif;display:block;margin:6px 0 2px}
.card span.s{color:var(--muted);font-size:.92rem;line-height:1.4;display:block}
"""

HEAD = """<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{title}</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;600;700&family=JetBrains+Mono&family=Source+Serif+4:opsz,wght@8..60,400;8..60,600&display=swap" rel="stylesheet">
<link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/styles/github.min.css" media="(prefers-color-scheme: light)">
<link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/styles/github-dark.min.css" media="(prefers-color-scheme: dark)">
<style>{css}</style></head><body>
"""

FOOT = """
<script src="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/highlight.min.js"></script>
<script src="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/languages/cpp.min.js"></script>
<script>
try{document.querySelectorAll('pre code').forEach(function(b){if(!b.className)b.className='language-cpp';hljs.highlightElement(b);});}catch(e){}
document.querySelectorAll('button.copy').forEach(function(btn){btn.addEventListener('click',function(e){
e.preventDefault();var t=document.getElementById(btn.dataset.target).innerText;
navigator.clipboard.writeText(t).then(function(){btn.textContent='Copied!';setTimeout(function(){btn.textContent='Copy code';},1500);});});});
</script></body></html>
"""


def parse(path):
    text = open(path, encoding="utf-8").read()
    meta = {}
    m = re.match(r"---\n(.*?)\n---\n", text, re.S)
    if m:
        for line in m.group(1).splitlines():
            if ":" in line:
                k, v = line.split(":", 1)
                meta[k.strip()] = v.strip()
        text = text[m.end():]
    return meta, text


def find_topics():
    topics = []
    for sec, sec_title in SECTIONS:
        sec_dir = os.path.join(ROOT, sec)
        for name in sorted(os.listdir(sec_dir)):
            d = os.path.join(sec_dir, name)
            if os.path.isdir(d):
                topics.append((sec, sec_title, name, d))
    return topics


def prerender_blocks(text):
    """```example / ```input / ```output fences -> styled HTML (examples are compiled by tools/check_examples.py)."""
    def ex(m):
        code = m.group(1)
        pastes = re.match(r"// paste:(.*)\n", code)
        note = ""
        if pastes:
            names = [x.strip() for x in pastes.group(1).split(",") if x.strip()]
            note = ('<p class="paste">Paste first (at the marker in the template): ' +
                    ", ".join(f"<code>{html.escape(n)}.cpp</code>" for n in names) + "</p>")
            code = code[pastes.end():]
        return (f'\n<div class="example">{note}<pre><code class="language-cpp">{html.escape(code.rstrip())}</code></pre></div>\n')
    def io(m):
        kind, body = m.group(1), m.group(2)
        return f'\n<div class="io"><span class="io-label">{kind.capitalize()}</span><pre>{html.escape(body.rstrip())}</pre></div>\n'
    text = re.sub(r"```example\n(.*?)```", ex, text, flags=re.S)
    text = re.sub(r"```(input|output)\n(.*?)```", io, text, flags=re.S)
    return text


def render_md(text):
    text = prerender_blocks(text)
    md = markdown.Markdown(extensions=["fenced_code", "tables", "sane_lists", "attr_list", "md_in_html"])
    out = md.convert(text)
    # tag the two main parts so they stand out
    out = out.replace("<h2>Part 1", '<h2><span class="part">Part 1 · black box</span>Part 1').replace(
        "<h2>Part 2", '<h2><span class="part">Part 2 · inside the box</span>Part 2')
    out = out.replace("<h2>Practice", '<h2><span class="part">Practice</span>Practice')
    out = out.replace('<h2><span class="part">Part 1 · black box</span>Part 1 — ', '<h2><span class="part">Part 1 · black box</span>')
    out = out.replace('<h2><span class="part">Part 2 · inside the box</span>Part 2 — ', '<h2><span class="part">Part 2 · inside the box</span>')
    return out


def main():
    topics = find_topics()
    pages = []
    missing = []
    for sec, sec_title, name, d in topics:
        src = os.path.join(SRC, name + ".md")
        if not os.path.exists(src):
            missing.append(name)
            continue
        meta, body = parse(src)
        code_file = meta.get("file", name + ".cpp")
        pages.append(dict(sec=sec, sec_title=sec_title, name=name, dir=d, meta=meta, body=body, code_file=code_file))
    if missing:
        print("MISSING docs for:", ", ".join(missing))
    # learning order: by section, then by level, then by the curated order below
    curated = ["template", "stl", "fast_io"]
    rank = {n: i for i, n in enumerate(curated)}
    sec_index = {s: i for i, (s, _) in enumerate(SECTIONS)}
    pages.sort(key=lambda p: (sec_index[p["sec"]], rank.get(p["name"], 99),
                              LEVELS.index(p["meta"].get("level", "Pupil")), p["name"]))

    for i, p in enumerate(pages):
        meta = p["meta"]
        level = meta.get("level", "Pupil")
        color = LEVEL_COLORS.get(level, "#666")
        code_path = os.path.join(p["dir"], p["code_file"])
        code = open(code_path, encoding="utf-8").read() if os.path.exists(code_path) else ""
        rel_code = os.path.relpath(code_path, ROOT)
        prev_link = next_link = ""
        if i > 0:
            q = pages[i - 1]
            prev_link = f'<a href="../../{q["sec"]}/{q["name"]}/{q["name"]}.html">← {html.escape(q["meta"].get("title", q["name"]))}</a>'
        if i + 1 < len(pages):
            q = pages[i + 1]
            next_link = f'<a href="../../{q["sec"]}/{q["name"]}/{q["name"]}.html">{html.escape(q["meta"].get("title", q["name"]))} →</a>'
        out = [HEAD.format(title=html.escape(meta.get("title", p["name"])), css=CSS)]
        out.append(f'<header class="top"><div class="in"><a href="../../index.html">CP Library</a><span>›</span>'
                   f'<span>{html.escape(p["sec_title"])}</span></div></header><main>')
        out.append(f'<span class="badge" style="background:{color}">{html.escape(level)}</span> '
                   f'<span class="path">{html.escape(rel_code)}</span>')
        out.append(f'<h1>{html.escape(meta.get("title", p["name"]))}</h1>')
        if meta.get("summary"):
            out.append(f'<p class="lede">{html.escape(meta["summary"])}</p>')
        out.append(render_md(p["body"]))
        if code:
            out.append('<h2><span class="part">Code</span>Full implementation</h2>')
            out.append(f'<p>This is exactly the file <code>{html.escape(rel_code)}</code>. '
                       'Paste it below the includes of <code>00_setup/template/template.cpp</code> '
                       '(the line marked <code>PASTE LIBRARY SNIPPETS HERE</code>).</p>')
            out.append(f'<details class="code" open><summary>{html.escape(p["code_file"])}'
                       f'<button class="copy" data-target="src">Copy code</button></summary>'
                       f'<pre><code class="language-cpp" id="src">{html.escape(code)}</code></pre></details>')
        out.append(f'<nav class="pn"><span>{prev_link}</span><span>{next_link}</span></nav></main>')
        out.append(FOOT)
        open(os.path.join(p["dir"], p["name"] + ".html"), "w", encoding="utf-8").write("\n".join(out))

    # index
    out = [HEAD.format(title="CP Library", css=CSS)]
    out.append('<header class="top"><div class="in"><b>CP Library</b><span class="path">C++17 · paste-ready snippets</span></div></header><main>')
    out.append('<h1>Competitive Programming Library</h1>')
    out.append('<p class="lede">Every data structure and algorithm is one paste-ready C++ snippet with its own guide. '
               'Each guide first shows how to <b>use</b> the thing as a black box, then explains how it works inside, '
               'then gives Codeforces problems to practise on.</p>')
    out.append('<blockquote><p><b>How to use:</b> start every problem from <code>00_setup/template/template.cpp</code>, '
               'then paste the snippets you need at the <code>PASTE LIBRARY SNIPPETS HERE</code> line. '
               'Snippets never clash with each other; a few say <code>Requires:</code> another snippet — paste that one first.</p></blockquote>')
    out.append('<p>Colour = the Codeforces rating band where the topic usually starts to matter: ' + " ".join(
        f'<span class="badge" style="background:{LEVEL_COLORS[l]}">{l}</span>' for l in LEVELS) + '</p>')
    for sec, sec_title in SECTIONS:
        sec_pages = [p for p in pages if p["sec"] == sec]
        if not sec_pages:
            continue
        out.append(f'<h2>{html.escape(sec_title)}</h2><div class="grid">')
        for p in sec_pages:
            level = p["meta"].get("level", "Pupil")
            out.append(f'<a class="card" href="{p["sec"]}/{p["name"]}/{p["name"]}.html">'
                       f'<span class="badge" style="background:{LEVEL_COLORS.get(level, "#666")}">{html.escape(level)}</span>'
                       f'<b>{html.escape(p["meta"].get("title", p["name"]))}</b>'
                       f'<span class="s">{html.escape(p["meta"].get("summary", ""))}</span></a>')
        out.append('</div>')
    out.append('</main>')
    out.append(FOOT)
    open(os.path.join(ROOT, "index.html"), "w", encoding="utf-8").write("\n".join(out))
    print(f"built {len(pages)} guides + index.html")
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
