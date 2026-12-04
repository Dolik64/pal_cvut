"""HTML pro nezmenene snimky zadani. Obrazky se nacitaji z mistnich souboru."""
import hashlib
import html
import json


def image_target(task):
    return 'obrazky-' + task.replace('_', '-')


def image_sections(root, tasks, anchor):
    images = json.loads((root / 'zadani/obrazky.json').read_text())['images']
    known = {t['id']: t for t in tasks}
    grouped = {}
    for row in images:
        source = root / row['path']
        assert hashlib.sha256(source.read_bytes()).hexdigest() == row['sha256'], source
        grouped.setdefault(row['task'], []).append(row)
    sections, search, cards = [], [], []
    for task, rows in grouped.items():
        title = rows[0]['title']
        safe_title = html.escape(title)
        target = image_target(task)
        first = rows[0]
        cards.append(
            f'<a class="card visual-card" href="#{target}">'
            f'<img src="{html.escape(first["path"])}" width="{first["width"]}" height="{first["height"]}" '
            f'loading="lazy" decoding="async" alt="Náhled zadání {safe_title}">'
            f'<h3>{safe_title}</h3><span class="tag">{len(rows)} snímek · otevřít zadání</span></a>')
        body = f'<a class="back" href="#obrazky-zadani">← Všechna zadání v obrázcích</a><h1>{safe_title}</h1>'
        if task in known:
            body += '<nav class="actions" aria-label="Související materiály">'
            for folder, ext, label in [('karty', 'md', 'Vysvětlení řešení'), ('reseni', 'cpp', 'C++ program'), ('zadani', 'txt', 'Text zadání')]:
                body += f'<a class="btn" href="#{anchor(folder+"/"+task+"."+ext)}">{label}</a>'
            body += '</nav>'
        else:
            body += '<p>K této úloze je zatím přiložený snímek zadání; samostatné řešení v archivu není.</p>'
        body += '<p>Snímek je beze změny včetně nákresů. Pro čtení drobného textu zvol původní velikost nebo otevři originál v nové kartě. Zachycuje jen část stránky viditelnou při pořízení.</p>'
        for i, row in enumerate(rows, 1):
            path = html.escape(row['path'])
            body += (
                f'<figure class="statement-image"><figcaption>Snímek {i} · {row["width"]} × {row["height"]} px</figcaption>'
                '<div class="actions"><button type="button" class="btn image-zoom" aria-pressed="false" hidden>Původní velikost</button>'
                f'<a class="btn" href="{path}" target="_blank" rel="noopener">Otevřít originál ↗</a></div>'
                f'<div class="image-viewport" tabindex="0" role="region" aria-label="Snímek zadání {safe_title}; při zvětšení lze posouvat">'
                f'<img src="{path}" width="{row["width"]}" height="{row["height"]}" loading="lazy" decoding="async" '
                f'alt="Původní zadání {safe_title}, snímek {i}"></div></figure>')
        body += '<p><a href="#obrazky-zadani">← Zpět na přehled obrázků</a></p>'
        sections.append(f'<section class="article" id="{target}">{body}</section>')
        search.append({'target': target, 'title': title + ' — původní obrázek', 'group': 'Obrázky zadání',
                       'status': 'Původní snímek', 'text': title + ' obrázek screenshot zadání nákres ' + task,
                       'algorithm': False})
    overview = ('<section class="article" id="obrazky-zadani"><a class="back" href="#top">← Rozcestník</a>'
                '<h1>Zadání v původní podobě</h1>'
                f'<p>{len(images)} nezměněných snímků. Vyber podle názvu nebo nákresu, otevři zadání a případně přejdi k vysvětlení či C++. Obrázky fungují bez internetu, pokud vedle START.html ponecháš složku zadani.</p>'
                '<div class="grid visual-gallery">' + ''.join(cards) + '</div></section>')
    return [overview, *sections], search, set(grouped)
