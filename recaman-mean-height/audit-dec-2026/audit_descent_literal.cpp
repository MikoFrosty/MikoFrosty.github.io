#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <map>
using I=std::int64_t;
int main() {
    constexpr I maxn=3'000'000, G=852655, C=930058;
    std::vector<std::uint32_t> first(1024);
    std::vector<I> a(maxn+1);
    auto seen_at=[&](I x){return x>=0&&x<(I)first.size()?I(first[x]):0;};
    std::map<I,I> roots;
    I mature=0,q3=0,q0=0,excluded=0,corridor_controls=0;
    I strip=0,first_down=0,double_down=0;
    for(I K=1;K<=maxn;K++) {
        I before=a[K-1], attempted=before-K;
        bool down=attempted>0&&!seen_at(attempted);
        a[K]=down?attempted:before+K;
        auto is_strip=[&](I t){I p=a[t]-3*t-6;return t>=1000000&&p>=G&&p<C&&(p-G)%3==0;};
        if(K>=1&&is_strip(K-1)){++strip;first_down+=down;}
        if(K>=2&&is_strip(K-2)&&down&&a[K-1]<a[K-2]){
            ++double_down;
            I t=K-2,r=t;
            while(r>0&&a[r]<a[r-1])--r;
            I Q=t-r+3, P=a[t]-3*t-6;
            if(r<1||a[r-1]+r!=a[r]||a[r]!=Q*r+P+Q*(Q+1)/2)return 10;
            std::cout<<"DD "<<t<<" P "<<P<<" root "<<r<<" Q "<<Q<<" root_value "<<a[r]<<'\n';
        }
        if(down) {
            I g=attempted;
            I neighbor=seen_at(g+1);
            if(K>g+5&&neighbor>0&&neighbor<K-2) {
                ++mature; I s=K-1,m=0;
                while(s>=2&&a[s]<a[s-1]&&a[s-1]>a[s-2]){s-=2;++m;}
                I p=g+3*m,h=g+3;
                while(seen_at(h))h+=3;
                if(!(p<h&&a[s]==s+p+1)){std::cerr<<"phase mismatch "<<K<<"\n";return 1;}
                if(s>=2&&s-2>p+6) {
                    if(a[s]>a[s-1]) {
                        ++q0;
                        if(a[s-1]!=p+1||a[s-1]>=s-1)return 2;
                    } else {
                        ++q3; I t=s-2;
                        if(!(a[s-1]<a[t]&&a[t]==3*t+p+6))return 3;
                        auto old=[&](I x){I at=seen_at(x);return at&&at<=t;};
                        I r=t;
                        while(r>0&&a[r]<a[r-1])--r;
                        I Q=t-r+3,A=r+Q+p;
                        if(r<1||a[r-1]+r!=a[r]||a[r]!=Q*r+p+Q*(Q+1)/2||
                           K!=r+Q+2*m||s!=r+Q-1||a[s]!=A)return 11;
                        for (I l=1;l<=Q-2;++l){
                           I e=Q-l,x=e*(r+l)+p+e*(e+1)/2;
                           if(a[r+l]!=x || (seen_at(x)&&seen_at(x)<=r))return 12;
                        }
                        for(I v=A-m;v<=A;++v)if(seen_at(v)&&seen_at(v)<=r)return 13;
                        ++roots[Q];
                        if(old(2*t+p+5))return 4;
                        for(I v=t+p+3-m;v<=t+p+3;++v)if(old(v))return 5;
                    }
                    I H=0;
                    for(I v=g+1;v<h;v++) {
                        if(!seen_at(v)){H=K;break;}
                        H=std::max(H,seen_at(v));
                    }
                    if(K>H+2*((h-g)/3-1)+3) {
                        ++corridor_controls;
                        if(a[s]>a[s-1])return 6;
                    }
                } else ++excluded;
            }
        }
        while(a[K]>=(I)first.size())first.resize(2*first.size());
        if(!first[a[K]])first[a[K]]=K;
    }
    for(auto [Q,c]:roots)std::cout<<"control Q "<<Q<<" count "<<c<<'\n';
    std::cout<<"mature "<<mature<<" quotient3 "<<q3<<" quotient0 "<<q0
        <<" index_guard "<<excluded<<" fully_occupied_control "<<corridor_controls<<"\n";
    std::cout<<"strip "<<strip<<" first_D "<<first_down<<" second_D "<<double_down<<"\n";
}
