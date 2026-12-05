#!/usr/bin/env python3
"""Ověř samostatné ukázky. Spusť python3 tools/test_postupy_automaty.py."""

import itertools
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

POSTUPY = Path(__file__).resolve().parents[1] / "postupy"
CXX = ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2"]

WORDS = r"""
int main() {
    mt19937 gen(9134);
    for (int rep = 0; rep < 1500; ++rep) {
        int n = 1 + gen()%5;
        int s = gen()%n;
        DFA d{s, vector<vector<int>>(n, vector<int>(2)), vector<char>(n)};
        NFA a{s, vector<vector<vector<int>>>(n, vector<vector<int>>(2)), vector<vector<int>>(n), vector<char>(n)};
        for(int u=0; u<n; ++u) {
            for(int c=0; c<2; ++c) {
                d.go[u][c] = static_cast<int>(gen()%(n+1))-1;
                for(int v=0; v<n; ++v) if(gen()%9==0) a.go[u][c].push_back(v);
            }
            for(int v=0; v<n; ++v) if(gen()%12==0) a.eps[u].push_back(v);
            d.final[u]=gen()%3==0;
            a.final[u]=gen()%3==0;
        }
        optional<vector<int>> shortestDFA, longestDFA, shortestNFA;
        bool infinite=false;
        for(int len=0;len<=2*n;++len) for(int code=0;code<(1<<len);++code) {
            vector<int> w;
            for(int j=len-1;j>=0;--j) w.push_back((code>>j)&1);
            int u=s;
            for(int c:w) if(u!=-1) u=d.go[u][c];
            if(u!=-1 && d.final[u]) {
                if(!shortestDFA) shortestDFA=w;
                if(!longestDFA || longestDFA->size()<w.size()) longestDFA=w;
                if(len>=n) infinite=true;
            }
            if(!shortestNFA && len<n) {
                set<pair<int,int>> active{{s,0}};
                vector<pair<int,int>> work{{s,0}};
                for(size_t i=0;i<work.size();++i) {
                    auto [v,j]=work[i];
                    if(j==len && a.final[v]) {shortestNFA=w;break;}
                    for(int e:a.eps[v]) if(active.emplace(e,j).second) work.emplace_back(e,j);
                    if(j<len) for(int e:a.go[v][w[j]]) if(active.emplace(e,j+1).second) work.emplace_back(e,j+1);
                }
            }
        }
        assert(shortest_word(d)==shortestDFA);
        auto longest=longest_word(d);
        assert(longest.infinite==infinite);
        assert(infinite || longest.word==longestDFA);
        assert(shortest_word(a)==shortestNFA);
    }
    cout<<"1500 DFA and epsilon-NFA reference cases passed\n";
}
"""

AUTOMATY = r"""
int main() {
    mt19937 gen(9481);
    for(int rep=0;rep<300;++rep) {
        NFA a;
        int n=1+gen()%7;
        a.start=gen()%n;
        a.go.assign(n,vector<vector<int>>(2));
        a.eps.resize(n);
        a.final.resize(n);
        for(int u=0;u<n;++u) {
            a.final[u]=gen()%3==0;
            for(int v=0;v<n;++v) {
                if(gen()%12==0) a.eps[u].push_back(v);
                for(int c=0;c<2;++c) if(gen()%12==0) a.go[u][c].push_back(v);
            }
        }
        DFA b=determinize(a);
        for(int code=1;code<128;++code) {
            vector<int> w;
            for(int mask=32;mask;mask/=2) if(code>=2*mask) w.push_back((code&mask)!=0);
            assert(accepts(a,w)==accepts(b,w));
        }
    }
    cout<<"38100 determinization checks passed\n";
}
"""

PRODUKT = r"""
bool accepts(const DFA &a,const vector<int> &w) {
    int u=a.start;
    for(int c:w) {
        u=a.go[u][c];
        if(u<0) return false;
    }
    return a.final[u];
}
int main() {
    mt19937 gen(8191);
    auto randomDFA=[&]() {
        int n=1+gen()%5;
        DFA d{static_cast<int>(gen()%n),vector<vector<int>>(n,vector<int>(2)),vector<char>(n)};
        for(int u=0;u<n;++u) {
            d.final[u]=gen()%3==0;
            for(int &v:d.go[u]) v=static_cast<int>(gen()%(n+1))-1;
        }
        return d;
    };
    for(int rep=0;rep<200;++rep) {
        auto a=randomDFA(),b=randomDFA();
        auto both=product(a,b,'&'),either=product(a,b,'|'),diff=product(a,b,'-');
        for(int code=1;code<128;++code) {
            vector<int> w;
            for(int mask=32;mask;mask/=2) if(code>=2*mask) w.push_back((code&mask)!=0);
            bool x=accepts(a,w),y=accepts(b,w);
            assert(accepts(both,w)==(x&&y));
            assert(accepts(either,w)==(x||y));
            assert(accepts(diff,w)==(x&&!y));
        }
    }
    cout<<"76200 product checks passed\n";
}
"""

def compile_program(directory, name, source):
    binary = directory / name
    subprocess.run([*CXX, str(source), "-o", str(binary)], check=True)
    return binary


def verify_cpp(directory, name, programs, harness):
    source = directory / f"{name}.cpp"
    bodies = [
        (POSTUPY / f"{program}.cpp").read_text(encoding="utf-8").split("int main()", 1)[0]
        for program in programs
    ]
    source.write_text(
        "#include <cassert>\n#include <random>\n#include <set>\n"
        + "\n".join(bodies)
        + harness,
        encoding="utf-8",
    )
    subprocess.run([compile_program(directory, name, source)], check=True)


def verify_regex(directory):
    binary = compile_program(directory, "regex", POSTUPY / "regex.cpp")
    patterns = ["(ab+c)*", "(a+@)b", "a+bc*", "(a+b)*c", "(@+c)*", "((a+b)*c+ab)*"]
    count = 0
    for pattern in patterns:
        oracle = re.compile(pattern.replace("+", "|").replace("@", "(?:)"))
        for length in range(5):
            for letters in itertools.product("abc", repeat=length):
                word = "".join(letters)
                actual = subprocess.check_output(
                    [binary], input=f"{pattern}\n{word}\n", text=True
                ).strip()
                expected = "ANO" if oracle.fullmatch(word) else "NE"
                if actual != expected:
                    raise AssertionError((pattern, word, expected, actual))
                count += 1
    print(f"{count} regex reference cases passed")


def main():
    with TemporaryDirectory(prefix="pal-postupy-automaty-") as workdir:
        directory = Path(workdir)
        verify_cpp(directory, "words", ["slova_dfa", "slova_nfa"], WORDS)
        verify_cpp(directory, "automaty", ["automaty"], AUTOMATY)
        verify_cpp(directory, "produkt", ["produkt"], PRODUKT)
        verify_regex(directory)


if __name__ == "__main__":
    main()
