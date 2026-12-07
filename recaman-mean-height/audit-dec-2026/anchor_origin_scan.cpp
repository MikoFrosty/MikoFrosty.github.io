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

struct Query{I j,E,l,s,A,H,k,ret,B,g;};
struct Src{I time=-1,h=-1,from=-1,lo=-1,hi=-1;char mode='-';};
struct History{Src first;std::map<std::pair<I,I>,Src> by_height_and_q;};
int main(int argc,char**argv){
 if(argc!=3)return 2;
 std::ifstream in(argv[1]);Checkpoints cp(argv[2]);
 std::vector<Query> qs;Query q;while(in>>q.j>>q.E>>q.l>>q.s>>q.A>>q.H>>q.k>>q.ret>>q.B>>q.g)qs.push_back(q);
 if(qs.empty())return 3;
 std::sort(qs.begin(),qs.end(),[](auto a,auto b){return a.s<b.s;});
 std::map<I,History> watched;
 for(auto e:qs)watched.try_emplace(e.E-1);
 Intervals vis;size_t at=0;I n=0,a=0,H=0,verified=0;cp.advance(0,0,0);
 auto remember=[&](I lo,I hi,I seed,I time,I ht,char mode){
   for(auto it=watched.lower_bound(lo);it!=watched.end()&&it->first<=hi;++it){
     I x=it->first,i=mode=='L'?time+2*(seed-x):mode=='H'?time+1+2*(x-lo):time;
     auto &h=it->second;
     if(h.first.time<0)h.first={i,ht,time,lo,hi,mode};
     h.by_height_and_q.try_emplace({ht,x/i},Src{i,ht,time,lo,hi,mode});
   }
 };
 std::cout<<"j,E,old_left,s,seed,H,pairs,return,B,landing,old_time,old_height,gap,old_q,origin,origin_mode,origin_lo,origin_hi,seed_interval_depth,any_universal_gap3,universal_gap3_at\n";
 while(at<qs.size()){
   while(at<qs.size()&&qs[at].s==n){
     auto x=qs[at++];
     if(x.A!=a||x.H!=H||!vis.has(x.E-1))throw std::logic_error("bad origin");
     auto h=watched.at(x.E-1);auto w=h.first;
     if(w.time<0||w.time>=n)throw std::logic_error("missing old anchor");
     auto p=vis.pred(x.E-1);
     if(p->first!=x.l||p->second!=x.E-1)throw std::logic_error("depth mismatch");
     I qold=(x.E-1)/w.time;
     std::cout<<x.j<<','<<x.E<<','<<x.l<<','<<x.s<<','<<x.A<<','<<x.H<<','<<x.k<<','<<x.ret<<','<<x.B<<','<<x.g<<','
        <<w.time<<','<<w.h<<','<<x.H-1-(w.h-qold)<<','<<qold<<','<<w.from<<','<<w.mode<<','<<w.lo<<','<<w.hi<<','
        <<x.E-x.l<<','<<h.by_height_and_q.count({x.H,4})<<','
        <<(h.by_height_and_q.count({x.H,4})?h.by_height_and_q.at({x.H,4}).time:-1)<<'\n';
     ++verified;
   }
   if(at==qs.size())break;
   I k=vis.pairs(n,a,1000000000000000LL);
   if(k){
     if(qs[at].s<n+2*k)throw std::logic_error("missed anchor genesis");
     remember(a-k,a-1,a,n,H,'L');remember(a+n+1,a+n+k,a,n,H+1,'H');
     cp.advance(n,a,k);vis.add(a-k,a-1);vis.add(a+n+1,a+n+k);a-=k;n+=2*k;
   }else{
     I x=a-n-1;bool d=x>=0&&!vis.has(x);++n;a=d?x:a+n;H+=d?-1:1;
     remember(a,a,a,n,H,'S');vis.add(a,a);cp.advance(n,a,0);
   }
 }
 std::cerr<<"checked "<<verified<<" checkpoints "<<cp.checked<<'\n';
}
