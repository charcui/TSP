// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include <getopt.h>
#include <string>
#include "graph.hpp"

void runMST(const Graph& g);
void runFASTTSP(const Graph& g);
void runOPTTSP(const Graph& g);

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mode;

    const option long_opts[] = {
        {"mode", required_argument, nullptr, 'm'},
        {"help", no_argument, nullptr, 'h'},
        {nullptr, 0, nullptr, 0}
    };

    while (true) {
        int opt = getopt_long(argc, argv, "m:h", long_opts, nullptr);
        if (opt == -1) break;

        if (opt == 'h') {
            std::cout << "Usage: ./drone --mode {MST|FASTTSP|OPTTSP}\n";
            return 0;
        }
        if (opt == 'm') mode = optarg;
    }

    if (mode.empty()) {
        std::cerr << "Missing --mode\n";
        return 1;
    }

    Graph g;
    g.readInput();

    if (mode == "MST") {
        if (!g.canBuildMST()) {
            std::cerr << "Cannot construct MST\n";
            return 1;
        }
        runMST(g);
    }
    else if (mode == "FASTTSP") {
        runFASTTSP(g);
    }
    else if (mode == "OPTTSP") {
        runOPTTSP(g);
    }
    else {
        std::cerr << "Unsupported mode\n";
        return 1;
    }

    return 0;
}
