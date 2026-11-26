#!/usr/bin/env python3
"""Rozdeli puvodni pal.txt beze zmen obsahu a vytahne ukazkove testy."""
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TASKS = [
    ("swimming_pools", "Swimming Pools Delivery Company Quandaries", "grafy", 2022, 2),
    ("network_transfer", "Network Software Transfer", "izomorfismus", 2022, 3),
    ("lehmer", "Counting Lehmer generators", "cisla", 2022, 4),
    ("lexicographic_word", "Lexicographically Smallest Word", "automaty", 2022, 5),
    ("chain_cutting", "Optimal Chain Cutting", "retezce", 2022, 6),
    ("utility_pipes", "Utility Pipes", "grafy", 2021, 1),
    ("conveyors", "Conveyor Reconfigurations", "grafy", 2021, 2),
    ("smugglers", "Smugglers vs Detectives", "izomorfismus", 2021, 3),
    ("incomplete_automaton", "Incomplete Automaton", "automaty", 2021, 4),
    ("counting_lcg", "Counting linear congruential generators", "cisla", 2021, 5),
    ("nonoverlap", "Non-overlapping matches", "retezce", 2021, 6),
    ("laser_highways", "Laser Highways System", "grafy", 2020, 1),
    ("minibus", "Connection-Safe Minibus Trips", "grafy", 2020, 2),
    ("border_networks", "Equivalence of Border Networks", "izomorfismus", 2020, 3),
    ("words_prefix", "Words with given prefix", "automaty", 2020, 4),
    ("matching_pairs", "Matching Pairs", "retezce", 2020, 5),
    ("combined_lcg", "Combined Linear Congruential Generators of Pseudorandom Numbers", "cisla", 2020, 6),
]

def main():
    source = ROOT.parent / "pal.txt"
    lines = source.read_text().splitlines()
    by_title = {row[1]: row for row in TASKS}
    starts = [i for i, line in enumerate(lines) if line in by_title]
    records = {}
    (ROOT / "zadani").mkdir(parents=True, exist_ok=True)
    for index, start in enumerate(starts):
        end = starts[index + 1] if index + 1 < len(starts) else len(lines)
        slug, title, category, year, number = by_title[lines[start]]
        block = "\n".join(lines[start:end]).strip() + "\n"
        if slug in records:
            original = (ROOT / "zadani" / f"{slug}.txt").read_text()
            assert original == block, f"Nestejne opakovani: {slug}"
            records[slug]["source_ranges"].append([start + 1, end])
            continue
        (ROOT / "zadani" / f"{slug}.txt").write_text(block)
        examples = re.findall(
            r"(?m)^Example (\d+)\s*\nInput\s*\n(.*?)\nOutput\s*\n(.*?)(?=\n\s*\n|\Z)",
            block, flags=re.S,
        )
        testdir = ROOT / "tests" / slug
        testdir.mkdir(parents=True, exist_ok=True)
        for number_ex, input_text, output_text in examples:
            (testdir / f"sample{number_ex}.in").write_text(input_text.strip() + "\n")
            (testdir / f"sample{number_ex}.out").write_text(output_text.strip() + "\n")
        records[slug] = dict(id=slug, title=title, category=category,
                             source_ranges=[[start + 1, end]], samples=len(examples),
                             source_url=f"https://cmp.felk.cvut.cz/~prusapa1/PAL/{year}/PAL{year}-{number:02}.html")
    assert len(starts) == 20 and len(records) == 17
    manifest = dict(source="../pal.txt", sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
                    blocks=len(starts), unique_tasks=len(records), tasks=list(records.values()))
    (ROOT / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n")
    print(f"{len(starts)} bloku, {len(records)} ruznych zadani, {sum(r['samples'] for r in records.values())} prikladu")

if __name__ == "__main__":
    main()
