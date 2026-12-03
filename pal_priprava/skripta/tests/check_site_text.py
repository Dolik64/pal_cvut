#!/usr/bin/env python3
"""Malé nezávislé referenční výpočty pro kapitoly 6 až 11."""

import argparse
from functools import lru_cache
from itertools import permutations
from pathlib import Path
import random
import subprocess


class Kontrola:
    def __init__(self, bin_dir):
        self.bin_dir = bin_dir
        self.pocet = 0

    def over(self, program, radky, odpoved):
        vstup = '\n'.join(radky) + '\n'
        vysledek = subprocess.run(
            [self.bin_dir / program], input=vstup, text=True,
            check=True, capture_output=True, timeout=5,
        ).stdout
        if vysledek != odpoved + '\n':
            raise AssertionError((program, vstup, odpoved, vysledek))
        self.pocet += 1


def precislovane_hrany(hrany, pocet, rng, posun=0):
    cisla = list(range(posun, pocet + posun))
    rng.shuffle(cisla)
    vysledek = [(cisla[a], cisla[b]) for a, b in hrany]
    rng.shuffle(vysledek)
    return vysledek


def jsou_izomorfni(pocet, hrany_a, hrany_b):
    sousede_a = [set() for _ in range(pocet)]
    sousede_b = [set() for _ in range(pocet)]
    for hrany, sousede in ((hrany_a, sousede_a), (hrany_b, sousede_b)):
        for a, b in hrany:
            sousede[a].add(b)
            sousede[b].add(a)

    poradi = sorted(range(pocet), key=lambda a: -len(sousede_a[a]))

    def hledej(obraz):
        if len(obraz) == pocet:
            return True
        a = poradi[len(obraz)]
        for b in range(pocet):
            if b in obraz or len(sousede_a[a]) != len(sousede_b[b]):
                continue
            if all((poradi[i] in sousede_a[a]) == (j in sousede_b[b])
                   for i, j in enumerate(obraz)):
                if hledej(obraz + [b]):
                    return True
        return False

    return hledej([])


def pridej_cyklus(hrany, koren, pocet, delka):
    uzly = [koren, *range(pocet, pocet + delka - 1), koren]
    hrany.extend(zip(uzly, uzly[1:]))
    return pocet + delka - 1


def molekuly(kontrola, rng):
    dvojice = [(0, 1)]
    pocet = pridej_cyklus(dvojice, 0, 2, 3)
    pocet = pridej_cyklus(dvojice, 1, pocet, 3)
    kontrola.over(
        '06_molekuly',
        [f'1 {pocet} {len(dvojice)}', *(f'{a + 1} {b + 1}' for a, b in dvojice)],
        '1',
    )

    for _ in range(35):
        redukovany = [(0, 1), (0, 2), (0, 3), (1, 4), (1, 5)]
        molekuly = []
        tridy = []
        delky = [rng.randint(3, 5), rng.randint(3, 5)]
        for _ in range(9):
            hrany = redukovany[:]
            pocet = 6
            for koren, delka in zip(rng.sample(range(2, 6), 2), delky):
                pocet = pridej_cyklus(hrany, koren, pocet, delka)
            hrany = precislovane_hrany(hrany, pocet, rng)
            molekuly.append(hrany)
            for i, (zastupce, cetnost) in enumerate(tridy):
                if jsou_izomorfni(pocet, zastupce, hrany):
                    tridy[i] = zastupce, cetnost + 1
                    break
            else:
                tridy.append((hrany, 1))
        radky = [f'{len(molekuly)} {pocet} {len(molekuly[0])}']
        radky += [f'{a + 1} {b + 1}' for hrany in molekuly for a, b in hrany]
        odpoved = ' '.join(map(str, sorted(cetnost for _, cetnost in tridy)))
        kontrola.over('06_molekuly', radky, odpoved)


def propojene_site(kontrola, rng):
    def nakresli_strom(tvar, koren):
        nonlocal pocet
        for podstrom in tvar:
            novy = pocet
            pocet += 1
            hrany.append((koren, novy))
            nakresli_strom(podstrom, novy)

    def zapis_strom(tvar):
        return '(' + ''.join(sorted(map(zapis_strom, tvar))) + ')'

    tvary = [(), ((),), ((), ()), (((),),), (((), ()), ()), ((((),),),)]
    for _ in range(65):
        servery = rng.randint(3, 10)
        hrany = [(i, (i + 1) % servery) for i in range(servery)]
        for a in range(servery):
            for b in range(a + 2, servery):
                if (b, a) not in hrany and rng.randrange(4) == 0:
                    hrany.append((a, b))
        pocet = servery
        varianty = rng.sample(tvary, 2)
        cetnosti = {zapis_strom(tvar): 0 for tvar in varianty}
        for koren in range(servery):
            typ = rng.choice(varianty)
            cetnosti[zapis_strom(typ)] += 1
            nakresli_strom(typ, koren)

        radky = [f'{pocet} {len(hrany)}']
        radky += [f'{a} {b}' for a, b in precislovane_hrany(hrany, pocet, rng)]
        kontrola.over('07_propojene_site', radky, ' '.join(map(str, sorted(cetnosti.values()))))


def castecne_site(kontrola, rng):
    for _ in range(65):
        pocet = rng.randint(2, 7)
        tunely = [(a, b) for a in range(pocet) for b in range(a + 1, pocet)
                  if rng.randrange(3) != 0] or [(0, 1)]
        plan = {tunel: rng.randint(1, 2) for tunel in tunely}
        schvalene = []
        radky = [f'{pocet} {len(tunely)}']
        radky += [f'{a} {b} {plan[a, b]}' for a, b in tunely]
        radky.append('6')
        mozneObrazy = [
            [plan.get(tuple(sorted((obraz[a], obraz[b])))) for a, b in tunely]
            for obraz in permutations(range(pocet))
        ]
        for index in range(1, 7):
            pevne = rng.sample(range(len(tunely)), rng.randint(1, len(tunely)))
            typy = {j: rng.randint(1, 2) for j in pevne}
            radky.append(str(len(pevne)))
            for j in pevne:
                a, b = tunely[j]
                radky.append(f'{b} {a} {typy[j]}')
            if any(None not in barvy and all(barvy[j] == typy[j] for j in pevne)
                   for barvy in mozneObrazy):
                schvalene.append(str(index))
        kontrola.over('08_castecne_site', radky, ' '.join(schvalene))

    # Oddělené dvojice mají stejnou topologii. Devět povinných silných
    # tunelů nelze obsadit osmi silnými tunely z plánu.
    radky = ['34 17']
    radky += [f'{2 * i} {2 * i + 1} {2 if i < 8 else 1}' for i in range(17)]
    radky += ['1', '9', *(f'{2 * i} {2 * i + 1} 2' for i in range(9))]
    kontrola.over('08_castecne_site', radky, '')


@lru_cache(maxsize=16384)
def levenshtein(a, b):
    tabulka = [[0] * (len(b) + 1) for _ in range(len(a) + 1)]
    for i in range(len(a) + 1):
        tabulka[i][0] = i
    for j in range(len(b) + 1):
        tabulka[0][j] = j
    for i, znak_a in enumerate(a, 1):
        for j, znak_b in enumerate(b, 1):
            tabulka[i][j] = min(
                tabulka[i - 1][j] + 1,
                tabulka[i][j - 1] + 1,
                tabulka[i - 1][j - 1] + (znak_a != znak_b),
            )
    return tabulka[-1][-1]


def slovo(rng, delka):
    return ''.join(rng.choices('abc', k=delka))


def nakladni_vlaky(kontrola, rng):
    overeno = 0
    while overeno < 90:
        formace = slovo(rng, rng.randint(2, 6))
        limit = rng.randint(1, len(formace) - 1)
        stanice = slovo(rng, rng.randint(1, 11))
        moznosti = []
        # Na malém vstupu zkusíme každou podmnožinu řezů mezi vagony.
        for rezy in range(1 << (len(stanice) - 1)):
            deleni = [0]
            deleni += [j for j in range(1, len(stanice)) if rezy & (1 << (j - 1))]
            deleni.append(len(stanice))
            if all(levenshtein(stanice[a:b], formace) <= limit
                   for a, b in zip(deleni, deleni[1:])):
                moznosti.append(len(deleni) - 1)
        if moznosti:
            odpoved = f'{min(moznosti)} {max(moznosti)}'
            kontrola.over('09_nakladni_vlaky', [stanice, formace, str(limit)], odpoved)
            overeno += 1


def hamming_slovnik(kontrola, rng):
    def vypocitej(text, slovnik, hranice):
        @lru_cache(None)
        def prohledej(zacatek, kratky_pred):
            if zacatek == len(text):
                return 0
            moznosti = []
            for konec in range(zacatek + 1, len(text) + 1):
                dil = text[zacatek:konec]
                if len(dil) < hranice and not kratky_pred:
                    moznosti.append(1 + prohledej(konec, True))
                for kandidat in slovnik:
                    if len(kandidat) == len(dil):
                        rozdily = sum(a != b for a, b in zip(kandidat, dil))
                        moznosti.append(rozdily + prohledej(konec, False))
            return min(moznosti, default=float('inf'))

        return prohledej(0, False)

    overeno = 0
    while overeno < 100:
        hranice = rng.randint(3, 8)
        slovnik = [slovo(rng, rng.randint(hranice, 19)) for _ in range(rng.randint(1, 5))]
        slovnik += slovnik[:1]
        text = slovo(rng, rng.randint(1, 35))
        odpoved = vypocitej(text, slovnik, hranice)
        if odpoved != float('inf'):
            kontrola.over(
                '10_hamming_slovnik', [f'{len(slovnik)} {hranice}', *slovnik, text], str(odpoved))
            overeno += 1
    text = 'z' + 'a' * 128 + 'z'
    kontrola.over('10_hamming_slovnik', ['1 20', 'a' * 130, text], '2')


def slovni_hra(kontrola, rng):
    def vypocitej(slova, limit):
        pocet = len(slova)
        nedosazitelne = pocet + 1
        vzdalenost = [
            [nedosazitelne if i != j else 0 for j in range(pocet)] for i in range(pocet)
        ]
        for i in range(pocet):
            for j in range(i + 1, pocet):
                if levenshtein(slova[i], slova[j]) <= limit:
                    vzdalenost[i][j] = vzdalenost[j][i] = 1
        # Floydův algoritmus zkouší každé slovo jako mezilehlý vrchol.
        for k in range(pocet):
            for i in range(pocet):
                for j in range(pocet):
                    vzdalenost[i][j] = min(vzdalenost[i][j], vzdalenost[i][k] + vzdalenost[k][j])
        return max(d for radek in vzdalenost for d in radek if d < nedosazitelne)

    for _ in range(100):
        limit = rng.randint(0, 5)
        pocet = rng.randint(1, 16)
        slova = [slovo(rng, rng.randint(0, 20)) for _ in range(pocet)]
        if rng.randrange(2):
            koren = slovo(rng, rng.randint(4, 20))
            for i in range(pocet // 2):
                znaky = list(koren)
                for pozice in rng.sample(range(len(koren)), rng.randint(0, 4)):
                    znaky[pozice] = slovo(rng, 1)
                slova[i] = ''.join(znaky)
        kontrola.over('11_slovni_hra', [f'{limit} {pocet}', *slova], str(vypocitej(slova, limit)))

    slova = ['a' * 10 + str(i % 3).replace('0', 'a').replace('1', 'b').replace('2', 'c')
             for i in range(67)]
    slova.extend(['z' * 14, 'z' * 15, 'z' * 16])
    kontrola.over('11_slovni_hra', [f'1 {len(slova)}', *slova], str(vypocitej(slova, 1)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    vychozi = Path(__file__).resolve().parents[2] / 'build' / 'skripta' / 'site_text'
    parser.add_argument('--bin-dir', type=Path, default=vychozi)
    args = parser.parse_args()
    kontrola = Kontrola(args.bin_dir.resolve())
    rng = random.Random(20261203)
    for skupina in (molekuly, propojene_site, castecne_site, nakladni_vlaky,
                    hamming_slovnik, slovni_hra):
        skupina(kontrola, rng)
    print(f'Kapitoly 6–11: {kontrola.pocet} ověřených vstupů.')


if __name__ == '__main__':
    main()
