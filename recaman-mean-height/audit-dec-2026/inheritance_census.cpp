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

// Audit every narrow-band state by incoming D-run length and first failed gate.
// Block history queries are valid because both probes for its low/high states
// are below all values already written in the current block (see notes).
int main(int argc,char**argv) {
    if(argc!=3)return 2;
    const I limit=std::stoll(argv[1]); Checkpoints cp(argv[2]);
    if(limit<4||limit>100000000000000000LL) return 3;
    constexpr I g=852655, h=930058, fill=3883017802360LL;
    Intervals seen; I t=0,a=0,dr=0,H=0,blocks=0,singles=0;
    struct Stat { I n=0,first=0,second=0,open=0; };
    std::map<std::pair<char,I>,Stat> counts;
    std::map<std::pair<I,char>,I> cohorts;
    std::cout<<"state,P,arrival,block,D_run,H,gate,probe,old_union_lo,old_union_hi\n";
    auto audit=[&](I n,I V,char source,I origin,I d,I height) {
       if(n<=fill)return;
       I P=V-3*n-6;
       if(P<g||P>=h||(P-g)%3)return;
       const I X=2*n+P+5, B=n+P+3;
       // X is always reached by D from a q3 high inside a complete UD pair.
       const bool first_blocked=source!='H'&&seen.has(X);
       if(source=='L'&&!first_blocked)throw std::logic_error("low block invariant");
       I gate= first_blocked?1:seen.has(B)?2:0;
       Stat& stat=counts[{source,d}];++stat.n;
       if(gate==1)++stat.first;else if(gate==2)++stat.second;else ++stat.open;
       if(gate==2||!gate) ++cohorts[{origin,source}];
       I q=gate==1?X:B;
       auto p=seen.pred(q);
       std::cout<<n<<','<<P<<','<<source<<','<<origin<<','<<d<<','<<height<<','<<gate<<','<<q<<','
       <<(gate?p->first:-1)<<','<<(gate?p->second:-1)<<'\n';
    };
    auto range=[&](I n,I V,I k,I slope,char source) {
        I P=V-3*n-6;
        if(P<g)return;
        I lo=std::max(I(0),(std::max(I(0),P-(h-3))+slope-1)/slope);
        I hi=std::min(k-1,(P-g)/slope);
        for(;lo<=hi&&(P-slope*lo-g)%3;++lo) {}
        for(I k=lo;k<=hi;k+=3) {
            I nn=n+2*k, pp=P-slope*k;
            audit(nn,3*nn+pp+6,source,t,source=='H'?0:k?1:dr,H+(source=='H'));
        }
    };
    cp.advance(0,0,0);
    while(t<limit-1) {
        I k=seen.pairs(t,a,(limit-t)/2);
        if(a>inf-t-k)throw std::overflow_error("guard");
        if(k){
            range(t,a,k,7,'L'); range(t+1,a+t+1,k,5,'H');
            cp.advance(t,a,k);
            seen.add(a-k,a-1);seen.add(a+t+1,a+t+k);a-=k;t+=2*k;dr=1;++blocks;
        } else {
            audit(t,a,'S',t,dr,H);
            I x=a-t-1; bool d=x>=0&&!seen.has(x);
            ++t;a=d?x:a+t;dr=d?dr+1:0;H+=d?-1:1;seen.add(a,a);
            cp.advance(t,a,0);++singles;
        }
    }
    std::cerr<<"end "<<t<<" value "<<a<<" blocks "<<blocks<<" singles "<<singles<<" intervals "<<seen.m.size()<<" checkpoints "<<cp.checked
      <<" g_seen "<<seen.has(g)<<" h_seen "<<seen.has(h)<<"\n";
    for(auto [key,x]:counts)std::cerr<<"kind "<<key.first<<" prior_D "<<key.second<<" candidates "<<x.n
       <<" gate1 "<<x.first<<" gate2 "<<x.second<<" open "<<x.open<<"\n";
    for(auto [key,c]:cohorts)std::cerr<<"untaken_at_first block_or_index "<<key.first<<" kind "<<key.second<<" count "<<c<<"\n";
}
