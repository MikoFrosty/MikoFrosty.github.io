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
struct Witness {I at=-1,s=-1,a=-1,pairs=-1,lo=-1,hi=-1,H=-1;char mode='S';};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    const I t=std::stoll(argv[1]),P=std::stoll(argv[2]),g=std::stoll(argv[3]),Horizon=std::stoll(argv[5]); I h=std::stoll(argv[4]);
    const I B=t+P+3,m=(P-g)/3,K=t+2*m+3;
    if((P-g)%3||m<0||K>Horizon)return 3;
    std::map<I,Witness> watch;
    for(I x:{B,B+1,B+2,B+3,B+6,B+9,B+15,B+18})watch.try_emplace(x);
    Intervals v; I n=0,a=0,H=0,firstG=-1,firstH=-1;
    auto print=[&](I x,Witness w){
        std::cout<<"source x "<<x<<" at "<<w.at<<" mode "<<w.mode<<" block "<<w.s<<" seed "<<w.a<<" pairs "<<w.pairs
          <<" lo "<<w.lo<<" hi "<<w.hi<<" height "<<w.H<<" c "<<(w.at>0?w.H-x/w.at:-1)<<'\n';
    };
    auto mark_hit=[&](I n,I a,I k){
        auto locate=[&](I x){if(a-k<=x&&x<a)return n+2*(a-x);if(a+n+1<=x&&x<=a+n+k)return n+1+2*(x-a-n-1);return I(-1);};
        if(firstG<0)firstG=locate(g);
        if(h>0&&firstH<0)firstH=locate(h);
    };
    while(n<Horizon){
        I k=v.pairs(n,a,(Horizon-n)/2);
        if(k) {
            if(a>inf-n-k)throw std::overflow_error("guard");
            if(n<=t&&t<n+2*k) {
                I d=t-n;
                if(d%2!=1||a+n+1+d/2!=3*t+P+6)throw std::logic_error("state mismatch");
                const auto b=v.pred(B);const auto after=v.m.lower_bound(B);
                if(h==0){
                  h=g+3;
                  for(;;){auto p=v.pred(h);if(p->second<h)break;h+=3*((p->second-h)/3+1);}
                }
                const auto corridor=v.pred(h-1);
                std::cout<<"probe_span "<<a-n-1<<" through "<<a-n-1-3*(k-1)<<'\n';
                std::cout<<"incident "<<t<<" P "<<P<<" g "<<g<<" h "<<h<<" first "<<firstG<<" block "<<n<<" seed "<<a
                  <<" pairs "<<k<<" is_last "<<(d==2*k-1)<<" H "<<H+1<<" c "<<H-2
                  <<" low_pre "<<(b==v.m.end()?-1:b->second)<<" low_next "<<(after==v.m.end()?-1:after->first)
                  <<" criterion "<<(t>h+2*((h-g)/3-1)+6)
                  <<" g_plus_1 "<<v.has(g+1)<<" corridor "<<(corridor!=v.m.end()&&corridor->first<=g+1&&corridor->second>=h-1)
                  <<" g_unseen "<<!v.has(g)<<" h_unseen "<<!v.has(h)<<" B_unseen "<<!v.has(B)<<" X_unseen "<<!v.has(2*t+P+5)<<'\n';
                for(auto [x,w]:watch)print(x,w);
            }
            if(t<n && K<=n+2*k&&n<K){
                I d=K-n, actual=d%2==0?a-d/2:a+n+1+d/2;
                std::cout<<"hit_state "<<K<<" value "<<actual<<" expected "<<g<<"\n";
            }
            mark_hit(n,a,k);
            auto update=[&](I lo,I hi,bool up){
                for(auto it=watch.lower_bound(lo);it!=watch.end()&&it->first<=hi;++it){
                    const I x=it->first,j=up?n+1+2*(x-lo):n+2*(a-x);
                    if(it->second.at<0)it->second={j,n,a,k,lo,hi,H+I(up),up?'H':'L'};
                }
            };
            update(a-k,a-1,false);update(a+n+1,a+n+k,true);
            v.add(a-k,a-1);v.add(a+n+1,a+n+k); a-=k;n+=2*k;
        } else {
            I p=a-n-1;bool up=p<0||v.has(p);
            if(n==t)std::cout<<"incident is singleton at "<<t<<" value "<<a<<"\n";
            ++n;a=up?a+n:p;H+=up?1:-1;
            if(a==g&&firstG<0)firstG=n;
            if(a==h&&firstH<0)firstH=n;
            if(n==K)std::cout<<"hit_state "<<K<<" value "<<a<<" expected "<<g<<"\n";
            auto it=watch.find(a);if(it!=watch.end()&&it->second.at<0)it->second={n,-1,-1,-1,a,a,H,'S'};
            v.add(a,a);
        }
    }
    std::cout<<"first_hit "<<firstG<<" predicted "<<K<<" first_h "<<firstH<<"\n";
}
