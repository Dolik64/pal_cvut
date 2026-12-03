#!/usr/bin/env python3
"""Slouci metadata 16 kapitol a vygeneruje prehled a stranky prikladu."""
from pathlib import Path
import hashlib,json,shutil
ROOT=Path(__file__).resolve().parents[1]

def main():
    chapters=[]
    for name in ['manifest_grafy.json','manifest_site_text.json','manifest_automaty_cisla.json']:
        data=json.loads((ROOT/'skripta'/name).read_text())
        chapters.extend(data['chapters'] if isinstance(data,dict) and 'chapters' in data else data)
    chapters.sort(key=lambda c:c['chapter'])
    assert [c['chapter'] for c in chapters]==list(range(1,17))
    rows=[];sample_count=0
    for c in chapters:
        cid=c['id'];assert (ROOT/'skripta/cpp'/f'{cid}.cpp').is_file();assert (ROOT/'skripta/navody'/f'{cid}.md').is_file()
        samples=sorted((ROOT/'skripta/tests'/cid).glob('sample*.in'))
        assert len(samples)==c['samples'],(cid,len(samples),c['samples'])
        text=[f'# {c["title"]} — vstupy a výsledky','',
              f'[Zpět na vysvětlení](../navody/{cid}.md) · [Otevřít C++](../cpp/{cid}.cpp)','',
              'Každý příklad spusť zvlášť. Do programu vlož pouze blok **Vstup**. Blok **Očekávaný výstup** je výsledek pro porovnání, nikoli další část vstupu.','']
        for i,p in enumerate(samples,1):
            out=p.with_suffix('.out');assert out.is_file();sample_count+=1
            text += [f'## Příklad {i}','',f'[Uložit vstup](../tests/{cid}/{p.name}) · [Uložit výstup](../tests/{cid}/{out.name})','',
                     '**Vstup**','', '```text',p.read_text().rstrip(),'```','','**Očekávaný výstup**','', '```text',out.read_text().rstrip(),'```','']
        dest=ROOT/'skripta/priklady'/f'{cid}.md';dest.parent.mkdir(exist_ok=True,parents=True);dest.write_text('\n'.join(text)+'\n')
        rows.append(f'| {c["chapter"]} | [{c["title"]}](skripta/navody/{cid}.md) | {c["summary"]} | [C++](skripta/cpp/{cid}.cpp) · [Příklady](skripta/priklady/{cid}.md) |')
    meta={'source':'zdroje/pal_skripta.pdf','source_title':'Programovací úlohy v Pokročilé Algoritmizaci','authors':['Marko Berezovský','Daniel Průša'],'source_date':'2026-10-14','samples':sample_count,'chapters':chapters}
    (ROOT/'skripta/manifest.json').write_text(json.dumps(meta,ensure_ascii=False,indent=2)+'\n')
    body='''# Skripta krok za krokem v C++

Všech **16 úloh z nového PDF** má vlastní vysvětlení běžnými slovy, samostatný C++17 program s českými komentáři a ukázkové vstupy. Vyber úlohu, otevři vysvětlení a podle horních tlačítek přejdi ke kódu či příkladům. Načítání a formát výsledku odpovídají konkrétnímu zadání ve skriptech.

**Jsi tu poprvé?** Otevři [Jak na to krok za krokem](SKRIPTA_ZACNI.md). Je tam první spuštění, slovníček i vysvětlení základních C++ zápisů. U nového zadání použij také [diagnostiku](DIAGNOSTIKA.md).

## Vyber podle toho, co potřebuješ vypočítat

| Číslo v PDF | Úloha a vysvětlení | Hlavní postup | Kód a ukázky |
|---|---|---|---|
'''
    body+='\n'.join(rows)+f'\n\nCelkem {sample_count} ukázkových vstupů ze skript. [Co bylo opraveno a doplněno](SKRIPTA_OPRAVY.md) · [Výsledky ověření](SKRIPTA_OVERENI.md).\n'
    body+='''
## Kterou úlohou začít

- **Grafy a cesty:** 1 → 2 → 4 → 5. Nejprve kostra, potom vrstvy BFS, skupiny dosažitelných vrcholů a navazující výpočty.
- **Řetězce a tabulky:** 9 → 10. Uč se přesný význam buňky a podmínku, kdy smíš vzít další úsek textu.
- **Automaty:** 13 → 12. Nauč se sledovat dva stavy současně a rozlišovat nejkratší od lexikograficky nejmenšího slova.
- **Čísla:** 15 → 14 → 16. Nejprve podmínky periody, potom dopočítávání parametrů a vlastnosti Lehmerova generátoru.
- **Složitější struktura sítí:** 6 → 7 → 8. Před kopírováním si vždy ověř, jaký tvar grafu zadání zaručuje.

Kapitoly 5 a 12 nemají v původním PDF hotový Java program. Zde mají nově doplněnou C++ implementaci. U dalších kapitol jde o převod řešení s vysvětlenými opravami a případnými změnami algoritmu; nejde o mechanickou záměnu syntaxe. Původní [PDF](zdroje/pal_skripta.pdf) zůstává přiložené.
'''
    (ROOT/'SKRIPTA.md').write_text(body)
    src=ROOT.parent/'pal_skripta.pdf';dest=ROOT/'zdroje/pal_skripta.pdf';shutil.copy2(src,dest)
    indexpath=ROOT/'zdroje/index.json';index=json.loads(indexpath.read_text());index=[c for c in index if c['original']!='pal_skripta.pdf']
    index.append({'original':'pal_skripta.pdf','packaged':'zdroje/pal_skripta.pdf','sha256':hashlib.sha256(src.read_bytes()).hexdigest(),'topic':'16 praktických úloh — český průvodce, C++ a příklady v sekci Skripta'})
    indexpath.write_text(json.dumps(index,ensure_ascii=False,indent=2)+'\n')
    print(f'{len(chapters)} kapitol, {sample_count} prikladu, {len(index)} zdrojovych dokumentu')
if __name__=='__main__':main()
