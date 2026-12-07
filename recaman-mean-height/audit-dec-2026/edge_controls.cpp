#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
using I=std::int64_t;
int main(int argc,char**argv){
    const I lim=argc>1?std::stoll(argv[1]):30'000'000;
    std::vector<std::uint32_t> first(1024);
    std::vector<I> a(lim+1);
    auto at=[&](I v)->I{return v>0&&v<(I)first.size()?first[v]:0;};
    I mature=0,eligible=0,withEarlier=0,coveredPre=0,strong=0,edgeB3=0,single=0;
    for(I K=1;K<=lim;K++){
        I down=a[K-1]-K;
        bool D=down>0&&!at(down);a[K]=D?down:a[K-1]+K;
        if(D&&K>down+5&&at(down+1)>0&&at(down+1)<K-2){
            ++mature;
            I g=down,s=K-1,m=0;
            while(s>=2&&a[s]<a[s-1]&&a[s-1]>a[s-2]){s-=2;++m;}
            I t=s-2,P=g+3*m;
            if(t>0&&P+6<t&&a[t]==3*t+P+6) {
                ++eligible;
                I u=t+1,r=0;
                while(u>=2&&a[u]<a[u-1]&&a[u-1]>a[u-2]){u-=2;++r;}
                if(!r)++single;
                if(r>=4&&a[t-6]==3*(t-6)+P+15+6&&P+21<t-6) {
                    I h=g+3;
                    while(at(h))h+=3;
                    if(h>P+15){
                        ++withEarlier;
                        bool corridor=true;
                        for(I v=g+1;v<h;v++)if(!at(v)||at(v)>u){corridor=false;break;}
                        if(corridor)++coveredPre;
                        I B=t+P+3,b=B+1;
                        auto before=[&](I x){return at(x)>0&&at(x)<=u;};
                        while(b<=B+9&&!before(b))++b;
                        bool dense=b<=B+3;
                        for(I x=b;x<=B+9;x++)if(!before(x))dense=false;
                        if(dense) {
                            ++strong;if(b==B+3)++edgeB3;
                            std::cout<<"g "<<g<<" K "<<K<<" h "<<h<<" t "<<t<<" P "<<P
                              <<" sweep_s "<<u<<" sweep_A "<<a[u]<<" pairs "<<r<<" B "<<B
                              <<" edge "<<b<<" B3first "<<at(B+3)<<" B9first "<<at(B+9)
                              <<" corridor "<<corridor<<" m "<<m<<"\n";
                        }
                    }
                }
            }
        }
        while(a[K]>=(I)first.size())first.resize(2*first.size());
        if(!first[a[K]])first[a[K]]=K;
    }
    std::cout<<"mature "<<mature<<" eligible "<<eligible<<" singleton "<<single<<" earlier_in_same_band "<<withEarlier
      <<" earlier_full_corridor "<<coveredPre<<" strong_boundary_crossing "<<strong<<" exact_edge_B_plus_3 "<<edgeB3<<"\n";
}
