#include <iostream>
#include <sstream>
#include <string>
#include <streambuf>
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#define KEEP EMSCRIPTEN_KEEPALIVE
#else
#define KEEP
#endif
#define main telecom_original_console_main
#include "main.cpp"
#undef main
static std::string browserOutput;
extern "C" KEEP const char* runAlgorithms(int sourceID,int searchDistance){std::ostringstream out;std::istringstream in("101\
Dehradun\
150\
500000\
102\
Haldwani\
120\
450000\
103\
Haridwar\
200\
600000\
"+std::to_string(searchDistance)+"\
");auto* oldIn=std::cin.rdbuf(in.rdbuf());auto* oldOut=std::cout.rdbuf(out.rdbuf());Tower towers[3];Link links[3]={{101,102,10},{102,103,15},{101,103,20}};int matrix[3][3]={0};inputTowers(towers,3);buildMatrix(towers,links,matrix,3,3);displayTowers(towers,3);displayLinks(links,3);displayMatrix(matrix);dijkstra(towers,matrix,3,sourceID);prim(towers,matrix,3);kruskal(towers,links,3,3);testSortingSearching(links,3);testDivideAndConquer();testGreedyAlgorithms();testDynamicProgramming();testRemainingAlgorithms(towers,links,matrix,3,3);std::cin.rdbuf(oldIn);std::cout.rdbuf(oldOut);browserOutput=out.str();return browserOutput.c_str();}
