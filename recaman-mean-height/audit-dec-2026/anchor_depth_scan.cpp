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

struct Ping{I j=-1,E=0,l=0,s=0,A=0,H=0,k=0;};
int main(int argc,char**argv){
 if(argc<3||argc>4)return 2;
 const I lim=std::stoll(argv[1]); const I min_j=1'000'000, max_p=argc>3?std::stoll(argv[3]):100'000'000;Checkpoints cp(argv[2]);
 Intervals vis; I n=0,a=0,H=0,total=0,bad=0,failed=0; Ping p;
 cp.advance(0,0,0);
 auto record=[&](const Ping& p,I r,I initial,I firstg){
  std::cout<<p.j<<' '<<p.E<<' '<<p.l<<' '<<p.s<<' '<<p.A<<' '<<p.H<<' '<<p.k<<' '<<r<<' '
   <<initial<<' '<<firstg<<'\n';
 };
 while(n<lim){
  I k=vis.pairs(n,a,(lim-n)/2);
  if(k){
   if(p.j>=0){
    // A complete UD block contains no singleton D. Until a q1 return in the
    // original segment, an active positive excursion cannot return via UD.
    // Once the segment changes no future return can be in that segment.
    const I end=n+2*k;
    if(H-(a-k)/end>p.H-1){record(p,0,0,0);p.j=-1;}
   }
   I j=n+2*k,E=a-k;
   I C=a-n-1-3*k; // the next low-side D offer
   if(j>=min_j&&j+2<lim&&E/j==1&&E-j>=3&&E-j<=max_p&&
        (C<0||vis.has(C))&&vis.has(E-1)){
    ++total; auto it=vis.pred(E-1);
    if(it->second!=E-1||vis.has(E))throw std::logic_error("wrong anchor");
    I l=it->first;
    if(l>j){
     ++bad;
     if(p.j>=0){record(p,0,0,0);p.j=-1;}
     p={j,E,l,n,a,H,k};
    }
   }
   cp.advance(n,a,k);
   vis.add(a-k,a-1);vis.add(a+n+1,a+n+k);a-=k;n=j;
  }else{
   I offer=a-n-1;bool D=offer>=0&&!vis.has(offer);
   ++n;a=D?offer:a+n;H+=D?-1:1;
   if(p.j>=0){
    I c=H-a/n;
    if(c==p.H-1&&H==p.H){
     if(n<=p.j+2||!D||a>=p.l)throw std::logic_error("bad return");
     ++failed;
     I P=a-n-1, g=-1;
     // Does the return immediately enter a legal alternating corridor and 
     // land at a positive value? Low branch values are a,a-1,...; upper
     // writes are higher than this and cannot obstruct the needed lows.
     if(P>0){
      I lower=vis.pred(a-1)->second;
      I m=(a-1)-lower;
      for(I i=0;i<=m&&P-3*i>0;){
        I v=P-3*i; auto it=vis.pred(v);
        if(it->second<v){g=v;break;}
        i+=(v-it->first)/3+1;
      }
     }
     record(p,n,a,g);p.j=-1;
    }else if(c>p.H-1){record(p,0,0,0);p.j=-1;}
   }
   vis.add(a,a);cp.advance(n,a,0);
  }
 }
 if(p.j>=0)record(p,-1,0,0);
 std::cerr<<"through "<<n<<" q1_UP_exits "<<total<<" short_depth "<<bad<<" same_segment_return "<<failed<<" checkpoints "<<cp.checked<<'\n';
}
