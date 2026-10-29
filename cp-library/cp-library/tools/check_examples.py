#!/usr/bin/env python3
"""Compile and run every worked example in docs_src/*.md and compare with its expected output.
An example is a ```example fence (first line may be `// paste: name1, name2`), followed by ```input and ```output fences.
Usage: python3 tools/check_examples.py [OUT_DIR]"""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out_dir = sys.argv[1] if len(sys.argv) > 1 else "/tmp/cp_examples"
os.makedirs(out_dir, exist_ok=True)
snippets = {os.path.basename(os.path.dirname(p)): p for p in glob.glob(os.path.join(ROOT, "0*", "*", "*.cpp"))}
snippets["stl"] = None
tmpl = open(os.path.join(ROOT, "00_setup/template/template.cpp")).read()
pre = tmpl[: tmpl.index("\n", re.search(r"^// =+ PASTE LIBRARY", tmpl, re.M).start()) + 1]
fail = total = 0
for md in sorted(glob.glob(os.path.join(ROOT, "docs_src", "*.md"))):
    name = os.path.basename(md)[:-3]
    text = open(md).read()
    for k, m in enumerate(re.finditer(r"```example\n(.*?)```\s*```input\n(.*?)```\s*```output\n(.*?)```", text, re.S)):
        total += 1
        code, inp, expected = m.groups()
        p = re.match(r"// paste:(.*)\n", code)
        names = [x.strip() for x in p.group(1).split(",") if x.strip()] if p else []
        body = pre
        for n in names:
            if n not in snippets:
                print(f"{name}: unknown snippet '{n}'"); fail += 1; continue
            if snippets[n]: body += open(snippets[n]).read() + "\n"
        body += code
        src = os.path.join(out_dir, f"{name}_{k}.cpp")
        exe = src[:-4]
        open(src, "w").write(body)
        r = subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", src, "-o", exe], capture_output=True, text=True)
        if r.returncode != 0:
            print(f"COMPILE FAIL {name}#{k}\n{r.stderr[:1500]}"); fail += 1; continue
        warn = [l for l in r.stderr.splitlines() if "warning" in l]
        if warn: print(f"WARNING {name}#{k}: {warn[0]}")
        r = subprocess.run([exe], input=inp, capture_output=True, text=True, timeout=20)
        got = r.stdout.strip().split()
        if got != expected.strip().split():
            print(f"WRONG OUTPUT {name}#{k}\n--- expected\n{expected.strip()}\n--- got\n{r.stdout.strip()}"); fail += 1
print(f"examples: {total - fail}/{total} OK")
sys.exit(1 if fail else 0)
