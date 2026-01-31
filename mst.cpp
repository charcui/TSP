// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "graph.hpp"
#include <vector>
#include <limits>
#include <iostream>

void runMST(const Graph& g) {
    std::size_t n = g.size();
    const double INF = std::numeric_limits<double>::infinity();

    std::vector<double> key(n, INF);
    std::vector<std::size_t> parent(n, static_cast<std::size_t>(-1));
    std::vector<bool> used(n, false);

    key[0] = 0.0;

    for (std::size_t rep = 0; rep < n; rep++) {
        std::size_t u = std::numeric_limits<std::size_t>::max();
        double best = INF;

        for (std::size_t i = 0; i < n; i++) {
            if (!used[i] && key[i] < best) {
                best = key[i];
                u = i;
            }
        }

        used[u] = true;

        for (std::size_t v = 0; v < n; v++) {
            if (!used[v] && g.allowedEdge(u, v)) {
                double w = g.dist(u, v);
                if (w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                }
            }
        }
    }

    double total = 0.0;
    for (std::size_t i = 1; i < n; i++) total += key[i];

    std::cout.setf(std::ios::fixed);
    std::cout.precision(2);
    std::cout << total << "\n";

    for (std::size_t i = 1; i < n; i++) {
        std::size_t a = parent[i];
        std::size_t b = i;
        if (a > b) std::swap(a, b);
        std::cout << static_cast<int>(a) << " "
            << static_cast<int>(b) << "\n";
    }
}
