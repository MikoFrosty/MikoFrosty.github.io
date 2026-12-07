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

struct Span{I born,lo,hi,count;std::vector<std::array<I,7>> sources;};
int main(int argc,char**argv){
 if(argc!=3)return 2;
 std::ifstream in(argv[1]); Checkpoints cp(argv[2]);
 std::vector<Span> spans;I t,lo,hi,c;while(in>>t>>lo>>hi>>c)spans.push_back({t,lo,hi,c,{}});
 if(spans.empty())return 3;
 Intervals seen; I n=0,a=0,H=0;const I end=spans.back().born;
 cp.advance(0,0,0);
 auto record=[&](I lo,I hi,I source,I k,I HH,I branch){
   for(auto &s:spans)if(n<s.born && lo<=s.hi && hi>=s.lo)
     s.sources.push_back({lo,hi,source,k,HH,branch,n});
 };
 while(n<end){
   I k=seen.pairs(n,a,(end-n)/2);
   if(k){
     for(const auto& s:spans)if(n<s.born&&s.born<n+2*k)throw std::logic_error("span starts inside batch");
     record(a-k,a-1,n,k,H,0);record(a+n+1,a+n+k,n,k,H+1,1);
     cp.advance(n,a,k);
     seen.add(a-k,a-1);seen.add(a+n+1,a+n+k);a-=k;n+=2*k;
   }else{
     I x=a-n-1;bool d=x>=0&&!seen.has(x);
     a=d?x:a+n+1;H+=d?-1:1;record(a,a,n+1,0,H,2);++n;seen.add(a,a);cp.advance(n,a,0);
   }
 }
 for(auto &s:spans){
   std::sort(s.sources.begin(),s.sources.end());
   std::cout<<"target_block "<<s.born<<" probe_min "<<s.lo<<" probe_max "<<s.hi<<" candidate_count "<<s.count<<" source_ranges "<<s.sources.size()<<'\n';
   I next=s.lo;size_t i=0;
   while(next<=s.hi){
     I best=next-1;std::array<I,7> chosen{};
     while(i<s.sources.size()&&s.sources[i][0]<=next){
       auto r=s.sources[i++]; if(r[1]>best){best=r[1];chosen=r;}
     }
     if(best<next)throw std::logic_error("coverage gap");
     std::cout<<"  older_range "<<chosen[0]<<' '<<chosen[1]<<" origin "<<chosen[2]
       <<" pairs "<<chosen[3]<<" height "<<chosen[4]<<" branch "<<chosen[5]<<'\n';
     next=best+1;
   }
 }
 std::cout<<"checkpoints "<<cp.checked<<'\n';
}
