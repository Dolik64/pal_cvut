#!/usr/bin/env python3
"""Offline HTML + ZIP. Export vyzaduje Markdown a Pygments; cteni nema zavislosti."""
import html,json,posixpath,re,zipfile
from pathlib import Path
from obrazky import image_sections, image_target
from barvy_kodu import color_blocks, CSS as CODE_CSS
ROOT=Path(__file__).resolve().parents[1]
CPP_SYNTAX_GROUP='C++ syntaxe'
def anchor(path):return 'file-'+re.sub(r'[^a-zA-Z0-9]+','-',path)
def main():
    import markdown
    docs=['README.md','SKRIPTA.md','SKRIPTA_ZACNI.md','SKRIPTA_OPRAVY.md','SKRIPTA_OVERENI.md','DIAGNOSTIKA.md','ALGORITMY.md','KOMBINACE.md','SABLONY.md','KONTROLA.md','TRENINK.md','MAPA_PREDMETU.md','NOVE_OVERENI.md','POSTUPY_OVERENI.md','KATALOG.md','NAVOD.md','OVERENI.md']
    algorithms=json.loads((ROOT/'algoritmy.json').read_text());tasks=json.loads((ROOT/'manifest.json').read_text())['tasks']
    skripta=json.loads((ROOT/'skripta/manifest.json').read_text())['chapters']
    visual_sections, visual_search, visual_tasks=image_sections(ROOT,tasks,anchor)
    files=[ROOT/p for p in docs]
    files += sorted((ROOT/'cpp_syntax').glob('*.md'))
    for chapter in skripta:
        for folder,ext in [('navody','md'),('cpp','cpp'),('priklady','md')]:
            files.append(ROOT/'skripta'/folder/f'{chapter["id"]}.{ext}')
    script_by_id={c['id']:c for c in skripta}
    files += [ROOT/'algoritmy'/f'{c["id"]}.md' for c in algorithms]
    files += sorted((ROOT/'sablony').glob('*.hpp'))+sorted((ROOT/'sablony').glob('*.cpp'))
    for t in tasks:files += [ROOT/'karty'/f'{t["id"]}.md',ROOT/'reseni'/f'{t["id"]}.cpp',ROOT/'zadani'/f'{t["id"]}.txt']
    rendered={p.relative_to(ROOT).as_posix() for p in files};sections=[];search=[]
    by_path={'algoritmy/'+c['id']+'.md':c for c in algorithms}
    for p in files:
        rel=p.relative_to(ROOT).as_posix();raw=p.read_text();chapter=script_by_id.get(p.stem) if rel.startswith('skripta/') else None;title=raw.splitlines()[0].lstrip('# ') if p.suffix=='.md' else rel
        def inline_cpp(m):
            path=m[1];source=ROOT/path
            assert source.is_file() and source.suffix=='.cpp' and source.parent==ROOT/'postupy',path
            download=posixpath.relpath(path,posixpath.dirname(rel))
            return '\n[Uložit tento samostatný program]('+download+')\n\n```cpp\n'+source.read_text().rstrip()+'\n```\n'
        raw=re.sub(r'<!-- CPP: (postupy/[a-zA-Z0-9_]+\.cpp) -->',inline_cpp,raw)
        def rewrite(m):
            label,link=m.groups()
            if '://' in link or link.startswith('#'):return m.group()
            target=posixpath.normpath(posixpath.join(posixpath.dirname(rel),link))
            if target in rendered:return f'[{label}](#{anchor(target)})'
            return f'[{label}]({target})'
        if p.suffix=='.md':
            # C++ lambda [&] (...) vypada jako Markdown odkaz. Kod nikdy neprepisuj.
            pieces=re.split(r'(```[\s\S]*?```|`[^`\n]+`)',raw)
            linked=''.join(part if i%2 else re.sub(r'\[([^\]]+)\]\(([^)]+)\)',rewrite,part) for i,part in enumerate(pieces))
            body=markdown.markdown(linked,extensions=['tables','fenced_code'])
        else:
            language=' class="language-cpp"' if p.suffix in {'.cpp','.hpp'} else ''
            body=f'<h1>{html.escape(rel)}</h1><p class="muted">Zdrojový kód / text přílohy. <a href="{html.escape(rel)}" download>Uložit soubor</a></p><pre><code{language}>{html.escape(raw)}</code></pre>'
        body=color_blocks(body)
        if rel.startswith('algoritmy/'):
            if '<h2>Podrobnosti a reference</h2>' in body:
                body=body.replace('<h2>Podrobnosti a reference</h2>','<details><summary>Podrobnosti, další varianty a podklady</summary>',1)+'</details>'
            code_count=[0]
            def code_anchor(m):
                code_count[0]+=1
                return '<pre class="syntax-code" id="'+anchor(rel)+'-kod-'+str(code_count[0])+'">'
            body=re.sub(r'<pre class="syntax-code">',code_anchor,body)
            if code_count[0]:
                jump=''.join(f'<a class="btn" href="#{anchor(rel)}-kod-{i}">Kód {i} na této stránce ↓</a>' for i in range(1,code_count[0]+1))
                body='<p><a href="#file-DIAGNOSTIKA-md">← Výběr postupu pro nové zadání</a></p><nav class="actions" aria-label="Přímý přístup ke kódu">'+jump+'</nav><p class="hint">Každý celý program má vlastní main a malou ukázku. Kopíruj jednu variantu; vstup a výstup uprav podle kroků B a D.</p>'+body
        if chapter:
            cid=chapter['id']
            title=chapter['title']+(' — C++' if p.suffix=='.cpp' else ' — příklady' if '/priklady/' in rel else ' — vysvětlení')
            if p.suffix=='.cpp':
                body=body.replace(f'<h1>{html.escape(rel)}</h1>',f'<h1>{html.escape(title)}</h1><p>Samostatný C++17 program s českými komentáři. Ulož celý kód jako main.cpp; přelož jen jeden program najednou.</p>')
            steps=[('navody','md','1 · Vysvětlení'),('cpp','cpp','2 · C++ program'),('priklady','md','3 · Vstupy a výsledky')]
            buttons=''.join(f'<a class="btn" href="#{anchor("skripta/"+folder+"/"+cid+"."+ext)}">{label}</a>' for folder,ext,label in steps)
            source=f'<a class="btn" href="zdroje/pal_skripta.pdf#page={chapter["pages"][0]}">Původní PDF · str. {chapter["pages"][0]}</a>'
            body='<p><a href="#file-SKRIPTA-md">← Všech 16 úloh ze skript</a> · <a href="#file-SKRIPTA-ZACNI-md">Jak na to od začátku</a></p><nav class="actions" aria-label="Části kapitoly">'+buttons+source+'</nav>'+body
            if '/navody/' in rel:
                toc=[]
                def heading(m):
                    hid=anchor(rel)+'-cast-'+str(len(toc)+1);toc.append((hid,re.sub('<[^>]+>','',m[1])));return '<h2 id="'+hid+'">'+m[1]+'</h2>'
                body=re.sub(r'<h2>(.*?)</h2>',heading,body)
                if toc:body='<details><summary>Na této stránce — přeskočit na část</summary><ul>'+''.join('<li><a href="#'+i+'">'+t+'</a></li>' for i,t in toc)+'</ul></details>'+body
        if rel.split('/')[0] in ['karty','reseni','zadani'] and p.stem in visual_tasks:
            body='<nav class="actions" aria-label="Původní zadání"><a class="btn" href="#'+image_target(p.stem)+'">Prohlédnout původní zadání s obrázky →</a></nav>'+body
        body=re.sub(r'<table>(.*?)</table>',r'<div class="table-scroll"><table>\1</table></div>',body,flags=re.S)
        c=by_path.get(rel);group=c['group'] if c else ('Archiv úloh' if rel.split('/')[0] in ['karty','reseni','zadani'] else 'C++ moduly' if rel.startswith('sablony/') else 'Průvodce')
        if rel.startswith('cpp_syntax/'):group=CPP_SYNTAX_GROUP
        if chapter:group='Skripta – C++' if p.suffix=='.cpp' else 'Skripta – příklady' if '/priklady/' in rel else 'Skripta – návody'
        status=c['status'] if c else 'C++17 · celý program' if chapter and p.suffix=='.cpp' else 'Krok za krokem' if chapter else 'Archiv' if group=='Archiv úloh' else group
        search.append({'target':anchor(rel),'title':title,'group':group,'status':status,'text':raw,'algorithm':bool(c)})
        sections.append(f'<section class="article" id="{anchor(rel)}"><a class="back" href="#top">← Zpět na rozcestník</a>{body}<p class="back"><a href="#top">← Rozcestník a vyhledávání</a></p></section>')
    sections.extend(visual_sections);search.extend(visual_search)
    groups=list(dict.fromkeys(c['group'] for c in algorithms))
    options=''.join(f'<option>{html.escape(g)}</option>' for g in groups+[CPP_SYNTAX_GROUP,'Obrázky zadání','Skripta – návody','Skripta – C++','Skripta – příklady','Průvodce','C++ moduly','Archiv úloh'])
    header='''<!doctype html><html lang="cs"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>PAL · Od zadání k řešení</title><script>document.documentElement.classList.add('js')</script>
<style>
:root{color-scheme:light;--bg:#f4f3ee;--paper:#fff;--ink:#172e31;--muted:#52666b;--line:#cbd9d6;--green:#00675c;--soft:#e6eeea}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font:17px/1.65 system-ui,-apple-system,sans-serif}a{color:var(--green);text-underline-offset:3px}button,input,select{font:inherit}button,a,input,select{touch-action:manipulation}button{cursor:pointer}a:focus-visible,button:focus-visible,input:focus-visible,select:focus-visible,summary:focus-visible{outline:3px solid #d29229;outline-offset:3px}.shell{max-width:1180px;margin:auto;padding:0 28px}
.topbar{border-bottom:1px solid var(--line);background:var(--paper)}.bar{display:flex;align-items:center;justify-content:space-between;gap:12px;padding-top:15px;padding-bottom:15px;flex-wrap:wrap}.brand{font-weight:850;font-size:21px;text-decoration:none;letter-spacing:1px}.brand span{font-weight:450;letter-spacing:0;font-size:14px;color:var(--muted);margin-left:12px}.bar nav{display:flex;gap:18px;font-size:14px;flex-wrap:wrap}.hero{padding:42px 0 24px}.eyebrow{font-size:13px;font-weight:750;letter-spacing:1.6px;text-transform:uppercase;color:var(--green)}h1,h2,h3{line-height:1.25;letter-spacing:-.02em}h1{font-size:clamp(30px,5vw,49px);max-width:850px;margin:12px 0 20px}.hero p{max-width:780px;color:var(--muted)}.actions{display:flex;flex-wrap:wrap;gap:10px;margin:22px 0}.btn{display:inline-block;background:var(--paper);border:1px solid var(--line);border-radius:8px;color:var(--green);padding:10px 16px;text-decoration:none;font-weight:650;font-size:15px}.btn.primary{background:var(--green);color:white;border-color:var(--green)}
.searchbox{display:grid;grid-template-columns:1fr 240px;gap:12px;margin:24px 0 14px}label{font-size:13px;font-weight:700;display:block;margin-bottom:5px}input,select{width:100%;border:1px solid #96aaa6;background:var(--paper);color:var(--ink);border-radius:7px;padding:12px}.hint,.muted{color:var(--muted);font-size:14px}.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:13px;margin:20px 0 40px}.card{display:block;background:var(--paper);border:1px solid var(--line);border-radius:10px;padding:18px 20px;text-decoration:none;color:var(--ink)}.card:hover{border-color:var(--green);box-shadow:0 3px 12px #163b3010}.card h3{font-size:18px;margin:10px 0}.card p{font-size:14px;color:var(--muted);margin:7px 0}.tag{font-size:11px;text-transform:uppercase;letter-spacing:.6px;color:var(--green);font-weight:750}.tag.status{float:right;color:var(--muted);margin-left:8px}.chooser{padding:20px;background:var(--soft);border-radius:10px;margin:22px 0}.chooser h2{margin-top:0;font-size:22px}.chooser select{max-width:430px}.chooser p{margin-bottom:0}.article{background:var(--paper);border:1px solid var(--line);border-radius:12px;margin:28px 0;padding:clamp(18px,4vw,48px);scroll-margin-top:16px;overflow-wrap:anywhere}.article h1{font-size:32px}.article h2{font-size:24px;margin-top:35px}.article h3{font-size:20px}.article p,.article li{max-width:970px}.back{font-size:13px}.js .article{display:none}.js .article.active{display:block}.js #nojs{display:none}[hidden]{display:none!important}.table-scroll{overflow:auto;margin:22px 0}table{border-collapse:collapse;width:100%;font-size:14px}td,th{border:1px solid var(--line);padding:10px;text-align:left;vertical-align:top}th{background:var(--soft)}pre{position:relative;background:#102e32;color:#e4f2ee;padding:20px;overflow:auto;white-space:pre;font:13px/1.65 ui-monospace,monospace;border-radius:8px}code{font-family:ui-monospace,monospace}p code,li code,td code{font-size:.88em;background:var(--soft);padding:2px 4px;border-radius:3px}.copy{font-size:13px;border:1px solid var(--line);background:var(--soft);color:var(--ink);padding:5px 12px;border-radius:5px;margin-top:8px}details{background:var(--soft);padding:14px 18px;border-radius:8px;margin:16px 0}summary{cursor:pointer;font-weight:650}footer{font-size:13px;border-top:1px solid var(--line);padding:24px 0;color:var(--muted)}.noscript{padding:18px}
.visual-card img{display:block;width:100%;height:auto;border:1px solid var(--line);border-radius:5px}.statement-image{margin:24px 0}.statement-image figcaption{font-size:14px;color:var(--muted)}.image-viewport{width:100%;overflow:auto;border:1px solid var(--line);background:white}.image-viewport img{display:block;width:100%;height:auto;max-width:none}.image-viewport.original img{width:auto}.image-viewport.original{max-height:75vh}
@media(max-width:680px){.shell{padding:0 16px}.searchbox,.grid{grid-template-columns:1fr}.hero{padding-top:25px}.tag.status{float:none;display:block;margin:4px 0}.bar nav{gap:12px}.article h1{font-size:26px}}
@media(prefers-color-scheme:dark){:root{color-scheme:dark;--bg:#101e22;--paper:#17292d;--ink:#e0eee9;--muted:#adc3bc;--line:#3a5550;--green:#7bd6b8;--soft:#213c39}.btn.primary{color:#102d25}.card:hover{box-shadow:none}pre{background:#0b1c20}}
@media print{body{background:white;color:black;font-size:11pt}.topbar,#index,footer,.back,.copy{display:none!important}.js .article,.article{display:block!important;border:0;break-before:page;margin:0;padding:0}.article h1{font-size:23pt}pre{white-space:pre-wrap;overflow-wrap:anywhere;color:black;background:#eee;font-size:8pt}details{display:block}details>*{display:block!important}.table-scroll{overflow:visible}}
</style></head><body><header class="topbar" id="top"><div class="shell bar"><a class="brand" href="#top">PAL<span>offline příručka · 04/12/2026</span></a><nav aria-label="Hlavní navigace"><a href="#obrazky-zadani">Obrázky zadání</a><a href="#file-SKRIPTA-md">Skripta v C++</a><a href="#file-DIAGNOSTIKA-md">Nové zadání</a><a href="#file-cpp-syntax-index-md">C++ syntaxe</a><a href="#file-SABLONY-md">C++ moduly</a><a href="#file-MAPA-PREDMETU-md">Podklady</a><a href="#file-KATALOG-md">Archiv úloh</a></nav></div></header>
<main class="shell"><div id="index"><div class="hero"><div class="eyebrow">Rozpoznej problém · vyber postup · uprav kód</div><h1>Z nového zadání<br>k fungujícímu řešení.</h1><p>34 algoritmických karet podle obsahu PAL. U každé najdeš podmínky použití, postup, příklad, místa k úpravě a typické chyby. Přednášky, návody i kódy jsou s tebou offline.</p><div class="actions"><a class="btn primary" href="#file-DIAGNOSTIKA-md">Začít diagnostiku →</a><a class="btn" href="#obrazky-zadani">Prohlédnout obrázky zadání →</a><a class="btn" href="#file-SKRIPTA-md">Nové: skripta krok za krokem →</a><a class="btn" href="#file-cpp-syntax-index-md">C++ syntaxe →</a><a class="btn" href="#file-KOMBINACE-md">Jak spojit algoritmy</a><a class="btn" href="#file-TRENINK-md">Vyzkoušet rozpoznávání</a></div><p class="hint">16 úloh ze skript v C++ · 6 obecných C++ hlaviček · 44 zdrojových dokumentů · 17 úloh v původním archivu. U karet rozlišujeme hotový modul a implementační recept.</p></div>
<div class="chooser"><h2>Co po tobě zadání chce?</h2><label for="problem">Vyber hlavní požadovaný výsledek</label><select id="problem"><option value="">Nejprve vyber typ výsledku…</option><option value="path">Nejlevnější / nejkratší cestu</option><option value="network">Propojit síť nebo rozdělit na skupiny</option><option value="word">Slovo splňující pravidla</option><option value="text">Výskyty v textu</option><option value="shape">Porovnat tvar sítí / stromů</option><option value="number">Pořadí, kombinace nebo periodu</option><option value="structure">Provádět operace datové struktury</option></select><p id="choice" aria-live="polite">Rozcestník nabízí podmíněné možnosti. Rozhodnutí ověř na přesném znění zadání.</p></div>
<div class="searchbox"><div><label for="query">Hledat v návodech, kódech i archivu</label><input id="query" type="search" placeholder="Např. záporné váhy, epsilon, rotace, perioda…" autocomplete="off"></div><div><label for="group">Oblast</label><select id="group"><option value="">Všechny oblasti</option>'''+options+'''</select></div></div><p id="result-count" class="hint" aria-live="polite"></p><div id="results" class="grid"></div><noscript><p class="noscript">JavaScript je vypnutý: níže jsou všechny kapitoly, použij Ctrl+F. <a href="#file-ALGORITMY-md">Obsah karet</a></p></noscript></div>
'''
    header=header.replace('</style>',CODE_CSS+'</style>',1)
    data=json.dumps(search,ensure_ascii=False).replace('<','\\u003c')
    script='''
const entries=JSON.parse(document.getElementById('search-data').textContent);
const norm=s=>s.normalize('NFD').replace(/[\\u0300-\\u036f]/g,'').toLowerCase();
const query=document.getElementById('query'), group=document.getElementById('group'), results=document.getElementById('results');
for(const x of entries){x.key=norm(x.title+' '+x.text);x.titleKey=norm(x.title)}
function render(){const q=norm(query.value.trim()),terms=q.split(/\\s+/).filter(Boolean),g=group.value;
 let found=entries.filter(x=>(g?x.group===g:(q?true:x.algorithm))&&terms.every(t=>x.key.includes(t)));
 if(q)found.sort((a,b)=>Number(terms.every(t=>b.titleKey.includes(t)))-Number(terms.every(t=>a.titleKey.includes(t))));
 results.replaceChildren();document.getElementById('result-count').textContent=found.length+' výsledků'+(!q&&!g?' · výchozí přehled algoritmů':'');
 for(const x of found){const a=document.createElement('a');a.className='card';a.href='#'+x.target;
 const tag=document.createElement('span');tag.className='tag';tag.textContent=x.group;
 const status=document.createElement('span');status.className='tag status';status.textContent=x.status;
 const h=document.createElement('h3');h.textContent=x.title;
 const p=document.createElement('p');p.textContent=x.algorithm?'Rozpoznání · kroky · příklad · úpravy · složitost · chyby':'Otevřít kapitolu nebo zdrojový text';
 a.append(tag,status,h,p);results.append(a)}
 if(!found.length){const p=document.createElement('p');p.textContent='Nic nenalezeno. Zkus obecnější pojem nebo zruš omezení oblasti.';results.append(p)}
}
function show(){const id=decodeURIComponent(location.hash.slice(1));const target=document.getElementById(id);const article=target?.closest('.article')||null;
 document.getElementById('index').hidden=!!article;document.querySelectorAll('.article').forEach(x=>x.classList.toggle('active',x===article));
 if(article){document.title=article.querySelector('h1,h2')?.textContent+' · PAL';if(target!==article)target.scrollIntoView();else window.scrollTo(0,0)}else{document.title='PAL · Od zadání k řešení';render()}}
window.addEventListener('hashchange',show);document.addEventListener('click',e=>{const a=e.target.closest('a[href^="#"]');if(a&&a.hash===location.hash){show()}});
query.addEventListener('input',render);group.addEventListener('change',render);
const link=(id,text)=>'<a href="#file-algoritmy-'+id+'-md">'+text+'</a>';
const choices={
path:'Všechny kroky stejně drahé → '+link('bfs','BFS')+'. Ceny jen 0/1 nebo nezáporné → '+link('cesty','0–1 BFS / Dijkstra')+'. Záporné ceny na DAG → '+link('dag','topologické DP')+'. Omezení historie → '+link('model','rozšířený stav')+'.',
network:'Nejlevnější propojení všech uzlů neorientovaného grafu → '+link('mst','Kruskal + DSU (minimální kostra)')+'. Vzájemná dosažitelnost v orientovaném grafu → '+link('scc','SCC')+'. Samotná dosažitelnost → '+link('bfs','BFS')+'.',
word:'Jedno pravidlo → '+link('automaty','DFA/NFA')+'. Více pravidel zároveň → '+link('produkt','produkt')+'. Nejkratší slovo, konečnost či maximum délky → '+link('slova','hledání v automatu')+'.',
text:'Jeden přesný vzor → '+link('presne','KMP / Boyer–Moore')+'. Slovník → '+link('aho','Aho–Corasick')+'. Chyby → '+link('editace','Hamming / Levenshtein')+'. Výběr bez překryvu → '+link('intervaly','intervaly')+'.',
shape:'Neobarvený strom → '+link('strom-iso','centra a kanonické typy')+'. Obecný malý graf nebo podgraf → '+link('graf-iso','backtracking s invarianty')+'. Ověř, zda záleží na kořeni, pořadí a barvách.',
number:'K-tá možnost → '+link('rank','rank/unrank')+'. Všechny možnosti → '+link('kombinace','generování')+'. Perioda LCG → '+link('lcg','číselné podmínky')+'. Obecná trajektorie → '+link('nahoda','Floyd')+'.',
structure:'Stačí minimum/slovník → '+link('haldy','halda')+' nebo '+link('hledani','STL')+'. Předepsaný tvar → '+link('avl','AVL')+', '+link('rb-splay','RB/splay')+', '+link('bstrom','B/B+')+'. Bitové klíče → '+link('patricia','trie')+'. Body → '+link('kd','k-d')+'.'};
document.getElementById('problem').addEventListener('change',e=>{document.getElementById('choice').innerHTML=choices[e.target.value]||'Rozhodnutí ověř na přesném znění zadání.'});
for(const pre of document.querySelectorAll('pre')){const b=document.createElement('button');b.type='button';b.className='copy';b.textContent='Kopírovat kód / text';b.addEventListener('click',async()=>{const text=pre.textContent;try{await navigator.clipboard.writeText(text);b.textContent='Zkopírováno'}catch{const sel=getSelection(),range=document.createRange();range.selectNodeContents(pre);sel.removeAllRanges();sel.addRange(range);b.textContent='Text označen — stiskni Ctrl+C'}});pre.before(b)}
for(const b of document.querySelectorAll('.image-zoom')){b.hidden=false;b.addEventListener('click',()=>{const v=b.closest('figure').querySelector('.image-viewport');const zoom=v.classList.toggle('original');b.setAttribute('aria-pressed',String(zoom));b.textContent=zoom?'Přizpůsobit šířce':'Původní velikost'})}
show();
'''
    footer='''</main><footer><div class="shell">PAL · osobní offline příprava · <a href="#file-NOVE-OVERENI-md">Co je ověřeno a jak</a> · <a href="#file-KONTROLA-md">Kontrola před odevzdáním</a><p>Pravidla zkoušky a školní hardware nejsou těmito materiály potvrzeny. Chain Cutting v archivu je pouze malá reference.</p></div></footer>'''
    out=header+''.join(sections)+footer+f'<script type="application/json" id="search-data">{data}</script><script>{script}</script></body></html>'
    (ROOT/'START.html').write_text(out)
    markup=re.sub(r'<script\b[^>]*>.*?</script>', '', out, flags=re.S)
    ids=set(re.findall(r'id="([^"]+)"',markup))
    for target in re.findall(r'href="#([^"]+)"',markup):assert target in ids,target
    # Odkazy do PDF a ostatnich priloh musi byt dostupne i v ZIP.
    for target in re.findall(r'(?:href|src)="([^"#][^"]*)"',markup):
        if '://' not in target:assert (ROOT/target.split('#')[0]).is_file(),target
    destination=ROOT.parent/'PAL_priprava_flash.zip'
    with zipfile.ZipFile(destination,'w',zipfile.ZIP_DEFLATED) as z:
        for p in sorted(ROOT.rglob('*')):
            if p.is_file() and not any(x in {'build','__pycache__'} for x in p.relative_to(ROOT).parts):z.write(p,Path(ROOT.name)/p.relative_to(ROOT))
    with zipfile.ZipFile(destination) as z:assert z.testzip() is None
    print(f'HTML {len(out.encode())} B; {len(sections)} sekci; ZIP {destination.stat().st_size} B')
if __name__=='__main__':main()
