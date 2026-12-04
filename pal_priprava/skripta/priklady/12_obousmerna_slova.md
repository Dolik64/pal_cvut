# Krátká obousměrná slova — vstupy a výsledky

[Zpět na vysvětlení](../navody/12_obousmerna_slova.md) · [Otevřít C++](../cpp/12_obousmerna_slova.cpp)

Každý příklad spusť zvlášť. Do programu vlož pouze blok **Vstup**. Blok **Očekávaný výstup** je výsledek pro porovnání, nikoli další část vstupu.

## Příklad 1

[Uložit vstup](../tests/12_obousmerna_slova/sample1.in) · [Uložit výstup](../tests/12_obousmerna_slova/sample1.out)

**Vstup**

```text
8 4
0 - a 1 b c d 5
1 - a b 2 c d
2 F a 6 b c 3 d
3 - a 4 b c d 4
4 F a b c d
5 - a b c 6 d
6 - a 2 b 7 c d
7 F a 4 b c 4 d
```

**Očekávaný výstup**

```text
abcd
```

## Příklad 2

[Uložit vstup](../tests/12_obousmerna_slova/sample2.in) · [Uložit výstup](../tests/12_obousmerna_slova/sample2.out)

**Vstup**

```text
9 3
0 - a 1 b 1 5 c
1 - a b 1 c 2
2 - a 3 b c
3 - a 4 b 4 c
4 F a b 3 c
5 - a b 6 c
6 - a 6 b c 7
7 - a b 8 c
8 - a b 3 c
```

**Očekávaný výstup**

```text
abbcaabb
```

## Příklad 3

[Uložit vstup](../tests/12_obousmerna_slova/sample3.in) · [Uložit výstup](../tests/12_obousmerna_slova/sample3.out)

**Vstup**

```text
8 5
0 - a 4 b c d e 1
1 - a b c d 5 e
2 - a 1 3 b c d e
3 F a b 0 c d 0 e
4 - a b 5 c d e
5 - a b c 6 d e
6 - a b 2 c d 7 e
7 F a 4 b c 4 d e 3 4
```

**Očekávaný výstup**

```text
abcba
```

