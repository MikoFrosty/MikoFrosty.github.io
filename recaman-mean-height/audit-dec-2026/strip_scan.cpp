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
struct Event { I index; char mode; bool blocked; };
struct Hole { I g, first=inf, neighbor=inf; std::vector<Event> events; };
I first_in_block(I x,I n,I a,I k) {
    if(a-k<=x&&x<a) return n+2*(a-x);
    if(a+n+1<=x&&x<=a+n+k) return n+2*(x-a-n-1)+1;
    return inf;
}
void gateway(Hole& h,I n,bool blocked,char mode) {
    if(n>h.g+3&&h.neighbor<n&&h.first>n) h.events.push_back({n,mode,blocked});
}
void inspect_single(std::vector<Hole>& hs,I n,I a,bool blocked) {
    const I g=a-2*n-3;
    for(auto& h:hs)if(h.g==g)gateway(h,n,blocked,'S');
}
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
int main(int argc,char**argv) {
    if(argc<2) return 2;
    const I limit=std::stoll(argv[1]), verify=argc>2?std::stoll(argv[2]):0;
    if(limit<0||limit>100000000000000000LL||verify<0||verify>limit)throw std::invalid_argument("invalid limits");
    Checkpoints cp(argc>3?argv[3]:nullptr); Literal literal;
    std::vector<Hole> hs; for(I g:{4,5,19,61,111,879,2405,1814,1355,2406,964419,852655,930058})hs.push_back({g,inf,inf,{}});
    Intervals v; I n=0,a=0,count=0, singles=0, batched=0,maxlen=0;
    cp.advance(0,0,0);
    constexpr I g0=852655, h0=930058, amin=1000000;
    I entries=0, firstD=0, twoD=0, corridor_end=-1, entries_after=0, firstD_after=0, twoD_after=0;
    I last1e12=-1,pending=-1,pendingP=0,latest=-1;
    std::set<I> corridor;
    for(I v=g0+1;v<h0;v++)corridor.insert(v);
    I corridor_first_complete=-1,corridor_last_value=-1,max_current_i=-1,max_current_value=-1;
    auto mark_range=[&](I lo,I hi,I start,I a,bool upper) {
        auto it=corridor.lower_bound(lo);
        while(it!=corridor.end()&&*it<=hi) {
            I v=*it;
            I i=upper?start+1+2*(v-a-start-1):start+2*(a-v);
            if(i>max_current_i){max_current_i=i;max_current_value=v;}
            it=corridor.erase(it);
        }
    };
    auto strip=[&](I t,I value){I p=value-3*t-6;return t>=amin&&p>=g0&&p<h0&&(p-g0)%3==0;};
    auto hitentry=[&](I lo,I hi,bool d) {
        if(lo>hi)return;
        I total=(hi-lo)/6+1;
        entries+=total; if(d)firstD+=total;
        if(corridor_end>=0){entries_after+=total;if(d)firstD_after+=total;}
        if(lo<=1000000000000LL)last1e12=std::max(last1e12,lo+6*((std::min(hi,I(1000000000000LL))-lo)/6));
        latest=std::max(latest,hi);
    };
    auto series=[&](I start,I value,I k,I delta,bool d){
        I p=value-3*start-6;
        if(p<g0)return;
        I lo=std::max(I(0), (std::max(I(0),amin-start)+1)/2);
        lo=std::max(lo,(std::max(I(0),p-(h0-3))+delta-1)/delta);
        I hi=std::min(k-1,(p-g0)/delta);
        while(lo<=hi&&(p-delta*lo-g0)%3!=0)++lo;
        if(lo<=hi)hitentry(start+2*lo,start+2*(lo+(hi-lo)/3*3),d);
    };
    while(n<limit) {
        I k=v.pairs(n,a,(limit-n)/2);
        if(k>0) {
            const I end=n+2*k;
            if(a>inf-n-k)throw std::overflow_error("value limit");
            pending=-1; // The step leaving n is U.
            series(n,a,k,7,false);
            series(n+1,a+n+1,k,5,true);
            I last=a+n+k;
            if(strip(end-1,last)){pending=end-1;pendingP=last-3*pending-6;}
            for(auto& h:hs) {
                if(h.first<=n)continue;
                if(h.first==inf)h.first=first_in_block(h.g,n,a,k);
                if(h.neighbor==inf)h.neighbor=first_in_block(h.g+1,n,a,k);
                const I r=a-2*n-h.g-3;
                if(r>=0&&r%5==0&&r/5<k)gateway(h,n+2*(r/5),true,'L');
                const I t=a-n-h.g-4;
                if(t>=0&&t%3==0&&t/3<k)gateway(h,n+2*(t/3)+1,false,'H');
            }
            cp.advance(n,a,k);
            while(literal.n<std::min(verify,end)) {
                const I d=literal.n+1-n;
                literal.next(d%2==0?a-d/2:a+n+1+d/2);
            }
            if(!corridor.empty()) {
                max_current_i=-1;
                mark_range(a-k,a-1,n,a,false);
                mark_range(a+n+1,a+n+k,n,a,true);
                if(corridor.empty()){corridor_first_complete=max_current_i;corridor_last_value=max_current_value;}
            }
            v.add(a-k,a-1);v.add(a+n+1,a+n+k);
            a-=k;n=end; ++count;batched+=2*k;maxlen=std::max(maxlen,2*k);
        } else {
            const I t=a-n-1;
            bool blocked=t<0||v.has(t);
            if(!blocked&&pending==n-1&&pending>=0){
                ++twoD;if(corridor_end>=0&&pending>=corridor_end)++twoD_after;
                std::cout<<"double_D "<<pending<<" potential "<<pendingP<<"\n";
            }
            pending=-1;
            if(strip(n,a)) {
                hitentry(n,n,!blocked);
                if(!blocked) {pending=n;pendingP=a-3*n-6;}
            }
            inspect_single(hs,n,a,blocked);
            if(a>inf-n)throw std::overflow_error("value limit");
            ++n;a=blocked?a+n:t;
            for(auto& h:hs) {
                if(a==h.g&&h.first==inf)h.first=n;
                if(a==h.g+1&&h.neighbor==inf)h.neighbor=n;
            }
            if(!corridor.empty()&&corridor.erase(a)&&corridor.empty()){corridor_first_complete=n;corridor_last_value=a;}
            v.add(a,a);if(n<=verify)literal.next(a);
            cp.advance(n,a,0);++singles;
        }
        if(corridor_end<0) {
            auto it=v.pred(h0-1);
            if(it!=v.m.end()&&it->first<=g0+1&&it->second>=h0-1)corridor_end=n;
        }
    }
    std::cout<<"band visits "<<entries<<" first_D "<<firstD<<" second_D "<<twoD
    <<" latest "<<latest<<" latest_through_1e12 "<<last1e12
    <<" corridor_seen_by_boundary "<<corridor_end<<" corridor_first_complete "<<corridor_first_complete<<" corridor_last_value "<<corridor_last_value<<" band_after_boundary "<<entries_after<<" first_D_after_boundary "<<firstD_after<<" double_D_after_boundary "<<twoD_after<<"\n";
    inspect_single(hs,n,a,a<n+1||v.has(a-n-1));
    std::cout<<"end "<<n<<" value "<<a<<" blocks "<<count<<" batched "<<batched<<" singleton "<<singles
             <<" intervals "<<v.m.size()<<" maximum_block "<<maxlen<<" literal "<<literal.n<<" checkpoints "<<cp.checked<<"\n";
    for(auto& h:hs) {
        std::cout<<"hole "<<h.g<<" first "<<(h.first==inf?-1:h.first)<<" neighbor "<<(h.neighbor==inf?-1:h.neighbor)<<" gateways "<<h.events.size();
        for(auto e:h.events)std::cout<<' '<<e.index<<':'<<e.mode<<':'<<(e.blocked?"blocked":"open");
        std::cout<<"\n";
    }
}
