#!/usr/bin/env python3
"""Malé nezávislé testy kapitol 12–16 na již přeložených programech."""

import argparse
from itertools import combinations, product
from math import gcd, isqrt, prod
from pathlib import Path
from random import Random
import subprocess


def prijima(automat, slovo):
    prechody, koncove = automat
    stavy = {0}
    for znak in slovo:
        stavy = {cil for stav in stavy for cil in prechody[stav][znak]}
    return bool(stavy & koncove)


def nejkratsi_slovo(abeceda, podminka, minimum):
    for delka in range(minimum, 8):
        for znaky in product(sorted(abeceda), repeat=delka):
            slovo = "".join(znaky)
            if podminka(slovo):
                return slovo
    return None


def nahodny_automat(rng, abeceda):
    n = rng.randrange(2, 6)
    prechody = [{znak: [cil for cil in range(n) if rng.random() < 0.3]
                 for znak in abeceda} for _ in range(n)]
    for radek in prechody:
        for cile in radek.values():
            rng.shuffle(cile)
    return prechody, {rng.randrange(n) for _ in range(rng.randrange(1, n))}


def tabulka(automat, abeceda):
    prechody, koncove = automat
    radky = [f"{len(prechody)} {len(abeceda)}"]
    for stav, popis in enumerate(prechody):
        tokeny = [str(stav), "F" if stav in koncove else "-"]
        for znak in abeceda:
            tokeny.extend([znak, *map(str, popis[znak])])
        radky.append(" ".join(tokeny))
    return "\n".join(radky) + "\n"


def hrany(automat, rng):
    prechody, koncove = automat
    radky = [f"{stav} {znak} {cil}"
             for stav, radek in enumerate(prechody)
             for znak, cile in radek.items() for cil in cile]
    rng.shuffle(radky)
    return "\n".join([f"{len(prechody)} {len(radky)}", *radky,
                      " ".join(map(str, sorted(koncove)))]) + "\n"


def testy_automat(rng, kontrola):
    kontrola("12_obousmerna_slova", "1 1\n0 F a\n", "")
    # Jazyk {aa, ab, ba}. Stav 1 je v seznamu dřív, z něj pokračuje jen b.
    kontrola("12_obousmerna_slova",
             "5 2\n0 - a 1 2 b 4\n1 - a b 3\n2 - a 3 b\n3 F a b\n4 - a 3 b\n",
             "aa")
    # Pořadí přechodů ze stejného prefixu a řádky se znaky abecedy mimo pořadí.
    kontrola("13_zarodecna_slova",
             "ba\n4 4\n0 a 1\n0 a 2\n1 b 3\n2 a 3\n3\n"
             "3 3\n0 a 1\n1 b 2\n1 a 2\n2\n", "aa")

    for _ in range(90):
        abeceda = "abc"[:rng.randrange(2, 4)]
        automat = nahodny_automat(rng, abeceda)
        slovo = nejkratsi_slovo(
            abeceda, lambda s: prijima(automat, s) and prijima(automat, s[::-1]), 0
        )
        if slovo is not None:
            kontrola("12_obousmerna_slova", tabulka(automat, abeceda), slovo)

    for _ in range(90):
        abeceda = rng.choice(("ba", "zax", "cba"))
        prvni = nahodny_automat(rng, abeceda)
        druhy = nahodny_automat(rng, abeceda)
        if 0 in prvni[1] and 0 in druhy[1]:
            continue
        slovo = nejkratsi_slovo(
            abeceda, lambda s: prijima(prvni, s) and prijima(druhy, s), 1
        )
        if slovo is not None:
            vstup = abeceda + "\n" + hrany(prvni, rng) + hrany(druhy, rng)
            kontrola("13_zarodecna_slova", vstup, slovo)


def mnozina_prvociselnych_delitelu(n):
    delitele = set()
    for p in range(2, isqrt(n) + 1):
        while n % p == 0:
            delitele.add(p)
            n //= p
    if n > 1:
        delitele.add(n)
    return delitele


def moduly_ze_ctvercu(prvocisla, horni_mez):
    for delka in range(1, len(prvocisla) + 1):
        for podmnozina in combinations(prvocisla, delka):
            soucin = prod(podmnozina)
            if soucin * soucin <= horni_mez:
                yield soucin, soucin * soucin


def testy_obnovy_lcg(rng, kontrola):
    def over(mez_prvocisel, mez_modulu, a, c, m, prvni, delka):
        posloupnost = [prvni]
        for _ in range(delka - 1):
            posloupnost.append((a * posloupnost[-1] + c) % m)
        vstup = f"{mez_prvocisel} {mez_modulu} {delka}\n"
        vstup += " ".join(map(str, posloupnost)) + "\n"
        kontrola("14_urceni_lcg", vstup, f"{a} {c} {m}")

    # Všechny rozdíly jsou 1, proto nepomáhá filtr z rozdílů ani determinantů.
    over(7, 49, 1, 1, 49, 35, 10)
    # Modul přes 10^18. NSD všech determinantů je právě m,
    # největší prvek posloupnosti vylučuje všechny jeho vlastní dělitele.
    soucin = 503 * 499 * 491 * 11
    m = soucin ** 2
    over(503, 2 * 10**18, m - 2 * soucin + 1, m - 2, m, m - 8765432198765, 30)
    for _ in range(35):
        mez_prvocisel = rng.choice((7, 11, 13))
        prvocisla = [p for p in (5, 7, 11, 13) if p <= mez_prvocisel]
        mez_modulu = rng.randrange(100, 8000)
        moduly = list(moduly_ze_ctvercu(prvocisla, mez_modulu))
        soucin, m = rng.choice(moduly)
        a = rng.randrange(soucin) * soucin + 1
        c = rng.choice([cislo for cislo in range(1, m) if gcd(cislo, m) == 1])
        delka = rng.randrange(10, 31)
        posloupnost = [rng.randrange(m)]
        for _ in range(delka - 1):
            posloupnost.append((a * posloupnost[-1] + c) % m)

        # Pro malé M zkusíme každé možné A a simulujeme všechny kroky.
        reseni = []
        for zaklad, modul in moduly:
            if modul <= max(posloupnost):
                continue
            for nasobitel in range(1, modul, zaklad):
                posun = (posloupnost[1] - nasobitel * posloupnost[0]) % modul
                if gcd(posun, modul) == 1 and all(
                    (nasobitel * pred + posun) % modul == cil
                    for pred, cil in zip(posloupnost, posloupnost[1:])
                ):
                    reseni.append((nasobitel, posun, modul))
        if len(reseni) == 1:
            over(mez_prvocisel, mez_modulu, *reseni[0], posloupnost[0], delka)


def testy_poctu_lcg(rng, kontrola):
    for f, m, x0, x1 in [(1, 8, 0, 1), (1, 4, 0, 1), (2, 12, 0, 1), (2, 12, 0, 0)]:
        kontrola("15_hledani_lcg", f"{f} {m} {x0} {x1}\n", "1" if m == 8 else "0")
    for _ in range(75):
        horni_mez = rng.randrange(2, 1200)
        x0, x1 = rng.randrange(horni_mez), rng.randrange(horni_mez)
        f = rng.randrange(1, 5)
        pocet = 0
        for m in range(max(2, x0 + 1, x1 + 1), horni_mez + 1):
            delitele = mnozina_prvociselnych_delitelu(m)
            if len(delitele) != f:
                continue
            for a in range(2, m):
                if (m % 4 != 0 or (a - 1) % 4 == 0) and all(
                    (a - 1) % p == 0 for p in delitele
                ):
                    break
            else:
                continue
            c = (x1 - a * x0) % m
            stav = x1
            perioda = 1
            while stav != x0 and perioda < m:
                stav = (a * stav + c) % m
                perioda += 1
            if c != 0 and stav == x0 and perioda == m:
                pocet += 1
        kontrola("15_hledani_lcg", f"{f} {horni_mez} {x0} {x1}\n", str(pocet))


def testy_lehmer(rng, kontrola):
    kontrola("16_lehmer", "3 40\n", "1 2")
    for _ in range(45):
        mez_modulu, mez_prvocisel = rng.randrange(3, 900), rng.randrange(3, 41)
        koreny = []
        for m in range(3, mez_modulu + 1):
            if any(m % p == 0 for p in range(2, isqrt(m) + 1)):
                continue
            if max(mnozina_prvociselnych_delitelu(m - 1)) > mez_prvocisel:
                continue
            # Pro každý kořen zkusíme spočítat, kdy se mocniny poprvé vrátí do 1.
            for koren in range(2, m):
                mocnina = koren
                exponent = 1
                while mocnina != 1:
                    mocnina = mocnina * koren % m
                    exponent += 1
                if exponent == m - 1:
                    koreny.append(koren)
                    break
        kontrola("16_lehmer", f"{mez_modulu} {mez_prvocisel}\n",
                 f"{len(koreny)} {max(koreny)}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    default_dir = Path(__file__).resolve().parents[2] / "build" / "skripta" / "bin"
    parser.add_argument("--bin-dir", type=Path, default=default_dir)
    args = parser.parse_args()
    pocty = {}

    def kontrola(id_ulohy, vstup, cekam):
        proces = subprocess.run(
            [str(args.bin_dir.resolve() / id_ulohy)], input=vstup,
            capture_output=True, text=True, timeout=5, check=True
        )
        assert proces.stdout == cekam + "\n", (id_ulohy, vstup, cekam, proces.stdout)
        pocty[id_ulohy] = pocty.get(id_ulohy, 0) + 1

    rng = Random(78324)
    testy_automat(rng, kontrola)
    testy_obnovy_lcg(rng, kontrola)
    testy_poctu_lcg(rng, kontrola)
    testy_lehmer(rng, kontrola)
    for uloha, pocet in pocty.items():
        print(f"{uloha}: {pocet} OK")


if __name__ == "__main__":
    main()
