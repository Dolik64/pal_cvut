#!/usr/bin/env python3
"""Malé nezávislé reference pro stav s výjimkou a intervalovou DP."""
from pathlib import Path
import subprocess,tempfile
R=Path(__file__).resolve().parents[1]
checks={
'model':r'''
int main(){ mt19937 gen(428);
for(int rep=0;rep<300;++rep){int n=1+gen()%6;Graf g(n);
vector<vector<int>> d(2*n,vector<int>(2*n,1000));for(int i=0;i<2*n;++i)d[i][i]=0;
for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(gen()%4==0){bool closed=gen()%2;pridejHranu(g,u,v,closed,false);for(int b=0;b+closed<2;++b)d[2*u+b][2*v+b+closed]=min(d[2*u+b][2*v+b+closed],1);}
for(int k=0;k<2*n;++k)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
for(int s=0;s<n;++s)for(int t=0;t<n;++t){int expected=min(d[2*s][2*t],d[2*s][2*t+1]);if(expected==1000)expected=-1;assert(cestaSJedinouVyjimkou(g,s,t)==expected);}}
cout<<"model: 300 grafu OK\n";}
''',
'dp':r'''
long long brute(vector<long long> a){if(a.size()<2)return 0;long long best=LLONG_MAX;for(size_t i=0;i+1<a.size();++i){auto b=a;long long cost=b[i]+b[i+1];b[i]=cost;b.erase(b.begin()+i+1);best=min(best,cost+brute(b));}return best;}
int main(){mt19937 gen(371);for(int rep=0;rep<250;++rep){vector<long long>a(gen()%8);for(auto& x:a)x=gen()%10;assert(nejlevnejsiSlouceni(a)==brute(a));}cout<<"dp: 250 vstupu OK\n";}
''',
'hledani':r'''
int main(){mt19937 gen(801);for(int rep=0;rep<300;++rep){vector<int>a(gen()%50);for(int& x:a)x=int(gen()%30)-15;auto original=a;priprav(a);for(int l=-20;l<=20;++l)for(int r=-20;r<=20;++r){int expected=0;for(int x:original)expected+=l<=x&&x<=r;assert(pocetVIntervalu(a,l,r)==expected);}for(int x=-20;x<=20;++x)assert(obsahuje(a,x)==(find(original.begin(),original.end(),x)!=original.end()));}cout<<"hledani: 300 poli OK\n";}
'''}
with tempfile.TemporaryDirectory() as tmp:
 for name,test in checks.items():
  p=Path(tmp)/'test.cpp';p.write_text((R/'postupy'/f'{name}.cpp').read_text().split('int main()')[0]+test)
  b=Path(tmp)/'test'
  subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror','-fsanitize=undefined','-fno-sanitize-recover=all',str(p),'-o',str(b)],check=True)
  subprocess.run([str(b)],check=True)
