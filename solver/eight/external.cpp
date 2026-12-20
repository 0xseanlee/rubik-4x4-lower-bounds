// Optional cross-check against S. Seth's MIT-licensed upstream core algorithm.
// Compile with -I pointing at the pinned src/e014 directory.
#include <algorithm>
#include <array>
#include <cassert>
#include <fstream>
#include <iostream>
#include <vector>
#include "unsat_pc.hpp"
#ifdef NDEBUG
#error Keep assertions enabled
#endif
int main(int argc,char** argv){
    assert(argc==7);
    for(int i=1;i<argc;i++){
        std::ifstream f(argv[i],std::ios::binary);
        std::vector<unsigned char> v(1<<23);
        f.read((char*)v.data(),v.size());assert(f);
        upc::MaskSet r;
        for(unsigned j=0;j<1<<23;j++)if(std::popcount(j)==12&&v[j]>8)r.set2(j);
        auto h=upc::peel(r,1,true);
        std::cout<<h.initial<<" "<<h.core<<" "<<h.rounds<<std::endl;
        assert(h.core<1024);
    }
}
