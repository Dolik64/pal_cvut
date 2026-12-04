# Náhradní propojení — vstupy a výsledky

[Zpět na vysvětlení](../navody/01_nahradni_propojeni.md) · [Otevřít C++](../cpp/01_nahradni_propojeni.cpp)

Každý příklad spusť zvlášť. Do programu vlož pouze blok **Vstup**. Blok **Očekávaný výstup** je výsledek pro porovnání, nikoli další část vstupu.

## Příklad 1

[Uložit vstup](../tests/01_nahradni_propojeni/sample1.in) · [Uložit výstup](../tests/01_nahradni_propojeni/sample1.out)

**Vstup**

```text
16 24 24 28
0 1 28
1 2 14
2 3 11
4 5 4
5 6 20
6 7 16
8 9 15
9 10 6
10 11 23
12 13 21
13 14 12
14 15 13
0 4 3
4 8 27
8 12 9
1 5 26
5 9 5
9 13 29
2 6 24
6 10 2
10 14 25
3 7 7
7 11 10
11 15 8
```

**Očekávaný výstup**

```text
135
0 1 28
1 5 26
10 14 25
```

## Příklad 2

[Uložit vstup](../tests/01_nahradni_propojeni/sample2.in) · [Uložit výstup](../tests/01_nahradni_propojeni/sample2.out)

**Vstup**

```text
8 13 8 11
0 1 11
1 4 10
4 7 6
7 6 8
6 3 9
3 0 7
0 2 12
2 5 1
5 7 13
1 2 2
2 3 4
4 5 3
5 6 5
```

**Očekávaný výstup**

```text
28
1 4 10
3 6 9
```

## Příklad 3

[Uložit vstup](../tests/01_nahradni_propojeni/sample3.in) · [Uložit výstup](../tests/01_nahradni_propojeni/sample3.out)

**Vstup**

```text
5 10 105 125
0 1 3
0 2 4
0 3 6
0 4 9
1 2 130
1 3 120
1 4 110
2 3 7
2 4 5
3 4 8
```

**Očekávaný výstup**

```text
18
1 3 120
1 4 110
```

