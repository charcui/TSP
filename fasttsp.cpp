// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "graph.hpp"
#include <vector>
#include <limits>
#include <iostream>
#include <algorithm>

static double tour_length(const Graph& g, const std::vector<std::size_t>& t) {
    double total = 0.0;
    std::size_t n = t.size();
    for (std::size_t i = 0; i + 1 < n; i++) total += g.dist(t[i], t[i + 1]);
    total += g.dist(t[n - 1], t[0]);
    return total;
}

void runFASTTSP(const Graph& g) {
    std::size_t n = g.size();
    if (n == 0) {
        std::cout.setf(std::ios::fixed);
        std::cout.precision(2);
        std::cout << "0.00\n\n";
        return;
    }
    std::vector<bool> used(n, false);
    std::vector<std::size_t> tour;
    tour.reserve(n);

    std::size_t cur = 0;
    tour.push_back(0);
    used[0] = true;

    // Nearest Neighbor
    for (std::size_t step = 1; step < n; step++) {
        double best = std::numeric_limits<double>::infinity();
        std::size_t bestv = 0;
        for (std::size_t v = 0; v < n; v++) {
            if (!used[v]) {
                double d = g.dist(cur, v);
                if (d < best) {
                    best = d;
                    bestv = v;
                }
            }
        }
        tour.push_back(bestv);
        used[bestv] = true;
        cur = bestv;
    }

    // 2-opt improvement
    bool improved = true;
    while (improved) {
        improved = false;
        for (std::size_t i = 0; i + 2 < n; i++) {
            for (std::size_t j = i + 2; j + 1 < n; j++) {
                double before = g.dist(tour[i], tour[i + 1]) + g.dist(tour[j], tour[j + 1]);
                double after = g.dist(tour[i], tour[j]) + g.dist(tour[i + 1], tour[j + 1]);
                if (after + 1e-12 < before) {
                    std::reverse(tour.begin() + i + 1, tour.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }

    double total = tour_length(g, tour);

    std::cout.setf(std::ios::fixed);
    std::cout.precision(2);
    std::cout << total << "\n";
    for (std::size_t i = 0; i < n; i++) {
        std::cout << tour[i] << (i + 1 < n ? " " : "");
    }
    std::cout << "\n";
}
