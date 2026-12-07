#include "model/Experimento.hpp"
#include <iostream>
#include <chrono>
#include <algorithm>
#include <filesystem>
#include <fstream>
int main(int argc,char** argv){try{
    unsigned h=argc>1?std::stoul(argv[1]):4; if(h<1||h>30)throw std::invalid_argument("Hilos: 1 a 30");
    std::filesystem::path dir=argc>2?argv[2]:"resultados";std::filesystem::create_directories(dir);
    std::vector<double> sec,par;std::vector<food::Resultado> a,b;
    auto medir=[&](unsigned n,auto& r){auto t=std::chrono::steady_clock::now();r=food::experimentar(n);return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();};
    std::ofstream tiempos(dir/"concurrencia.csv");tiempos<<"repeticion,hilos,tiempo_ms\n";
    for(int k=0;k<7;++k){double s,p;if(k%2==0){s=medir(1,a);p=medir(h,b);}else{p=medir(h,b);s=medir(1,a);}sec.push_back(s);par.push_back(p);tiempos<<k+1<<",1,"<<s<<'\n'<<k+1<<','<<h<<','<<p<<'\n';}
    for(std::size_t j=0;j<a.size();++j){auto x=a[j].indicadores,y=b[j].indicadores;if(x.entregados!=y.entregados||x.vencidos!=y.vencidos||x.distancia!=y.distancia||x.jain!=y.jain)throw std::runtime_error("Resultados divergentes entre hilos.");}
    food::exportarCSV(a,(dir/"resultados.csv").string());food::exportarEntradas((dir/"escenarios.csv").string());
    std::sort(sec.begin(),sec.end());std::sort(par.begin(),par.end());
    std::cout<<"30 escenarios x 2 metodos x 7 dias\nMediana secuencial (ms): "<<sec[3]<<"\nMediana "<<h<<" hilos (ms): "<<par[3]<<"\nSpeedup: "<<sec[3]/par[3]<<"\nResultados equivalentes (sin comparar tiempos)\nCSV: "<<dir<<'\n';
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
