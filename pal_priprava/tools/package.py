#!/usr/bin/env python3
"""Vytvori offline HTML a ZIP. Pro export HTML vyzaduje vyvojovy balicek Markdown.
Pro prohlizeni vysledneho START.html neni Python ani Markdown potreba.
"""
import hashlib
import html
import json
import posixpath
from pathlib import Path
import re
import zipfile

ROOT = Path(__file__).resolve().parents[1]

def anchor(path):
    return 'file-' + re.sub(r'[^a-zA-Z0-9]+', '-', path)

def main():
    try:
        import markdown
    except ImportError:
        raise SystemExit('Export HTML potrebuje knihovnu Markdown. Hotove START.html lze otevrit bez ni.')
    files=[ROOT/'README.md',ROOT/'KATALOG.md',ROOT/'NAVOD.md',ROOT/'OVERENI.md']
    manifest=json.loads((ROOT/'manifest.json').read_text())
    for task in manifest['tasks']:
        files += [ROOT/'karty'/f"{task['id']}.md",ROOT/'reseni'/f"{task['id']}.cpp",ROOT/'zadani'/f"{task['id']}.txt"]
    for file in files:
        assert file.is_file(),file
    rendered={file.relative_to(ROOT).as_posix() for file in files}
    sections=[]
    for file in files:
        relative=file.relative_to(ROOT).as_posix()
        content=file.read_text()
        if file.suffix=='.md':
            def rewrite(match):
                label,link=match.groups()
                if '://' in link or link.startswith('#'):return match.group()
                target=posixpath.normpath(posixpath.join(posixpath.dirname(relative),link))
                if target in rendered:return f'[{label}](#{anchor(target)})'
                return f'[{label}]({target})'
            content=re.sub(r'\[([^\]]+)\]\(([^)]+)\)',rewrite,content)
            body=markdown.markdown(content,extensions=['tables','fenced_code'])
        else:
            body=f'<h2>{html.escape(relative)}</h2><pre><code>{html.escape(content)}</code></pre>'
        sections.append(f'<section id="{anchor(relative)}"><a class="back" href="#top">Nahoru na rozcestník</a>{body}</section>')
    nav=''.join(f'<li><a href="#{anchor("karty/"+task["id"]+".md")}">{html.escape(task["title"])}</a>'
                +(' <strong>malá reference</strong>' if task['id']=='chain_cutting' else '')+'</li>' for task in manifest['tasks'])
    header='''<!doctype html><html lang="cs"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>PAL offline manuál a řešení</title>
<style>
:root{color-scheme:light dark}body{font:17px/1.6 system-ui,sans-serif;max-width:1100px;margin:auto;padding:30px;color:#182c3a;background:#fafbfc}
h1,h2,h3{line-height:1.25;color:#133a55}a{color:#075da8}section{border-top:2px solid #dae3ea;margin-top:45px;padding-top:20px;scroll-margin-top:16px}
pre{background:#edf2f6;padding:18px;overflow:auto;font:14px/1.5 ui-monospace,monospace;border-radius:6px}code{font-family:ui-monospace,monospace}
table{border-collapse:collapse;width:100%;font-size:15px}td,th{border:1px solid #cad6de;padding:9px;text-align:left;vertical-align:top}th{background:#e6eef4}
nav{background:#e8f1f7;padding:20px;border-radius:8px}nav ol{columns:2;column-gap:35px}nav li{break-inside:avoid}.back{font-size:13px}
@media(max-width:700px){body{padding:16px}nav ol{columns:1}table{display:block;overflow:auto}}
@media(prefers-color-scheme:dark){body{background:#101a22;color:#dce7ee}h1,h2,h3{color:#b9ddf4}a{color:#8ac9ff}pre,nav,th{background:#192c3a}td,th{border-color:#3d5363}}
@media print{body{max-width:none;color:black;background:white;font-size:11pt}nav,.back{display:none}section{break-before:page}pre{white-space:pre-wrap;font-size:8pt}}
</style><body><header id="top"><h1>PAL offline manuál a řešení</h1>
<p>17 zadání podle témat, 16 implementací pro celé zadání a jedna přesná malá reference. Hledej pomocí Ctrl+F. Všechny návody, kódy a texty zadání jsou přímo v tomto souboru.</p>
<p><a href="#file-KATALOG-md">Katalog</a> · <a href="#file-NAVOD-md">Jak upravovat kód</a> · <a href="#file-OVERENI-md">Výsledky testů a omezení</a></p></header>
'''
    (ROOT/'START.html').write_text(header+'<nav><ol>'+nav+'</ol></nav>'+''.join(sections)+'</body></html>')
    # Kontrola vsech interni odkazu dokumentu pred zabalenim.
    contents=(ROOT/'START.html').read_text()
    ids=set(re.findall(r'id="([^"]+)"',contents))
    for target in re.findall(r'href="#([^"]+)"',contents):assert target in ids,target
    destination=ROOT.parent/'PAL_priprava_flash.zip'
    with zipfile.ZipFile(destination,'w',zipfile.ZIP_DEFLATED) as archive:
        for file in sorted(ROOT.rglob('*')):
            if not file.is_file() or any(part in {'build','__pycache__'} for part in file.relative_to(ROOT).parts):continue
            archive.write(file,Path(ROOT.name)/file.relative_to(ROOT))
    with zipfile.ZipFile(destination) as archive:assert archive.testzip() is None
    print(f'{destination.name}: {destination.stat().st_size} B, HTML {len(contents.encode())} B')

if __name__=='__main__':main()
