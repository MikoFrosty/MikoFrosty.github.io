#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <set>
#include <string>
#include <vector>
using I = std::int64_t;
constexpr I inf = std::numeric_limits<I>::max() / 4;

struct Intervals {
    std::map<I,I> m{{0,0}};
    auto pred(I x) const { auto it=m.upper_bound(x); return it==m.begin()?m.end():std::prev(it); }
    bool has(I x) const { auto it=pred(x);return it!=m.end()&&it->second>=x; }
    void add(I a,I b) {
        assert(a>=0 && b>=a);
        auto p=m.lower_bound(a);
        if(p!=m.begin()&&std::prev(p)->second>=a-1) --p;
        while(p!=m.end()&&p->first<=b+1) {
            a=std::min(a,p->first);b=std::max(b,p->second);p=m.erase(p);
        }
        m.emplace_hint(p,a,b);
    }
    I pairs(I n,I a,I limit) const {
        if(a<=0||limit==0) return 0;
        const auto p=pred(a-1); // at least 0 is occupied.
        if(p==m.end()) throw std::logic_error("0 missing from visited history");
        limit=std::min(limit,a-1-std::min(a-1,p->second));
        for(I k=0;k<limit;) {
            const I offer=a-n-1-3*k;
            if(offer<=0)return limit;
            const auto it=pred(offer);
            if(it==m.end()||it->second<offer)return k;
            k+=(offer-it->first)/3+1;
        }
        return limit;
    }
};
struct Checkpoints {
    std::map<I,I> rows;
    std::map<I,I>::const_iterator it;
    I checked=0;
    explicit Checkpoints(const char* path) {
        if(path) {
            std::ifstream f(path);
            if(!f)throw std::runtime_error("cannot read checkpoints");
            I n,a; while(f>>n>>a)rows.emplace(n,a);
        }
        it=rows.cbegin();
    }
    void advance(I n,I a,I k) {
        while(it!=rows.end()&&it->first<=n+2*k) {
            I d=it->first-n;
            if(d<0)throw std::logic_error("missed checkpoint");
            I actual=d%2==0?a-d/2:a+n+1+d/2;
            if(actual!=it->second)throw std::logic_error("checkpoint mismatch at "+std::to_string(it->first));
            ++checked;++it;
        }
    }
};
struct Literal {
    std::vector<std::uint8_t> bits=std::vector<std::uint8_t>(1024);
    I n=0,a=0;
    Literal(){bits[0]=1;}
    void next(I expected) {
        I t=a-(++n);
        bool free=t>=0&&(t/8>=(I)bits.size()||!(bits[t/8]&(1u<<(t%8))));
        a=free?t:a+n;
        if(a!=expected)throw std::logic_error("literal mismatch at "+std::to_string(n));
        while(a/8>=(I)bits.size())bits.resize(2*bits.size());
        bits[a/8]|=1u<<(a%8);
    }
};

// Every DD's second D is a singleton in greedy UD batching.
// A DD two moves out of q3 is detected at its intermediate state:
// a_n-2n-3 is exactly P, and the preceding step must be D.
int main(int argc,char**argv){
  if(argc!=3)return 2;
  const I limit=std::stoll(argv[1]);
  if(limit<4||limit>100000000000000000LL)return 3;
  Checkpoints cp(argv[2]);
  constexpr I g=852655,h=930058,fill=3883017802360LL;
  Intervals seen; I n=0,a=0,dr=0,blocks=0,singles=0,dd_pre=0,dd_post=0,root=-1,rootA=-1,exits=0;
  std::map<I,I> hist_pre,hist_post;
  cp.advance(0,0,0);
  while(n<limit){
    I k=seen.pairs(n,a,(limit-n)/2);
    if(a>inf-n-k)throw std::overflow_error("guard");
    if(k){
      cp.advance(n,a,k);
      root=n+2*k-1;rootA=a+n+k;
      seen.add(a-k,a-1);seen.add(a+n+1,a+n+k);
      a-=k;n+=2*k;dr=1;++blocks;
    }else{
      I x=a-n-1;const bool d=x>=0&&!seen.has(x);
      if(d&&dr){
        if(dr==1)++exits;
        I P=a-2*n-3;
        if(n-1>=1000000&&P>=g&&P<h&&(P-g)%3==0){
          I Q=dr+2;
          if(root!=n-dr || rootA!=Q*root+P+Q*(Q+1)/2)
            throw std::logic_error("descent root mismatch");
          const bool after=n-1>fill;
          ++(after?dd_post:dd_pre);++(after?hist_post:hist_pre)[Q];
          std::cout<<"DD "<<n-1<<" P "<<P<<" root "<<root<<" Q "<<Q<<" root_value "<<rootA<<'\n';
        }
      }
      if(d&&dr==0){root=n;rootA=a;}
      ++n;a=d?x:a+n;dr=d?dr+1:0;seen.add(a,a);cp.advance(n,a,0);++singles;
    }
  }
  std::cout<<"end "<<n<<" value "<<a<<" blocks "<<blocks<<" DD_run_starts "<<exits<<" singles "<<singles<<" intervals "<<seen.m.size()
    <<" checkpoints "<<cp.checked<<" DD_pre "<<dd_pre<<" DD_post "<<dd_post<<" g_seen "<<seen.has(g)<<" h_seen "<<seen.has(h)<<'\n';
  for(const auto* groups:{&hist_pre,&hist_post})for(auto [Q,c]:*groups)std::cout<<(groups==&hist_pre?"pre ":"post ")<<"Q "<<Q<<" count "<<c<<'\n';
}
