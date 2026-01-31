// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "graph.hpp"
#include <vector>
#include <limits>
#include <iostream>
#include <algorithm>
#include <queue>
#include <cassert>

static double bestCostGlobal;
static std::vector<std::size_t> bestTourGlobal;
 
static std::vector<std::vector<double>> buildDistMatrix(const Graph& g) {
    std::size_t n = g.size();
    std::vector<std::vector<double>> dist(n, std::vector<double>(n, 0.0));
    for (std::size_t i = 0; i < n; i++)
        for (std::size_t j = 0; j < n; j++)
            dist[i][j] = g.dist(i, j);
    return dist;
}
 // prim's
static double mst_cost_on_set(const std::vector<std::size_t>& nodes,
    const std::vector<std::vector<double>>& dist) {
    std::size_t m = nodes.size();
    if (m <= 1) return 0.0;
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> key(m, INF);
    std::vector<bool> used(m, false);
    key[0] = 0.0;
    double total = 0.0;
    for (std::size_t it = 0; it < m; it++) {
        std::size_t u = m; // invalid
        double best = INF;
        for (std::size_t i = 0; i < m; i++) {
            if (!used[i] && key[i] < best) { best = key[i]; u = i; }
        }
        used[u] = true;
        total += key[u];
        for (std::size_t v = 0; v < m; v++) {
            if (!used[v]) {
                double d = dist[nodes[u]][nodes[v]];
                if (d < key[v]) key[v] = d;
            }
        }
    }
    return total;
}
 
static double lower_bound_partial(double costSoFar,
    std::size_t last,
    const std::vector<std::size_t>& unvisited,
    const std::vector<std::vector<double>>& dist) {
    std::size_t m = unvisited.size();
    if (m == 0) {
        return costSoFar + dist[last][0];
    }
    if (m == 1) {
        double via = dist[last][unvisited[0]] + dist[unvisited[0]][0];
        return costSoFar + via;
    }

    double mstcost = mst_cost_on_set(unvisited, dist);

    // min edge from last to unvisited
    double minLast = std::numeric_limits<double>::infinity();
    for (std::size_t v : unvisited) minLast = std::min(minLast, dist[last][v]);

    // min edge from unvisited to start (0)
    double minToStart = std::numeric_limits<double>::infinity();
    for (std::size_t v : unvisited) minToStart = std::min(minToStart, dist[v][0]);

    return costSoFar + mstcost + minLast + minToStart;
}
 
static void dfs_bb(const std::vector<std::vector<double>>& dist,
    std::vector<bool>& used,
    std::vector<std::size_t>& path,
    double costSoFar) {
    std::size_t n = dist.size();
    std::size_t k = path.size();
    std::size_t last = path.back();
     
    std::vector<std::size_t> unvisited;
    unvisited.reserve(n - k);
    for (std::size_t i = 0; i < n; i++) if (!used[i]) unvisited.push_back(i);

    double lb = lower_bound_partial(costSoFar, last, unvisited, dist);
    if (lb >= bestCostGlobal) return;

    if (unvisited.empty()) {
        double total = costSoFar + dist[last][0];
        if (total < bestCostGlobal) {
            bestCostGlobal = total;
            bestTourGlobal = path;
        }
        return;
    }
     
    std::vector<std::pair<double, std::size_t>> nexts;
    nexts.reserve(unvisited.size());
    for (std::size_t v : unvisited) nexts.emplace_back(dist[last][v], v);
    std::sort(nexts.begin(), nexts.end());

    for (auto& p : nexts) {
        std::size_t v = p.second;
        // choose
        used[v] = true;
        path.push_back(v);
        double newCost = costSoFar + dist[last][v];

        // quick pruning
        if (newCost < bestCostGlobal) {
            dfs_bb(dist, used, path, newCost);
        }

        // unchoose
        path.pop_back();
        used[v] = false;
    }
}

void runOPTTSP(const Graph& g) {
    std::size_t n = g.size();
    if (n == 0) {
        std::cout.setf(std::ios::fixed); std::cout.precision(2);
        std::cout << "0.00\n\n";
        return;
    } 
    auto dist = buildDistMatrix(g);
     
    std::vector<bool> usedInit(n, false);
    std::vector<std::size_t> tourInit;
    tourInit.reserve(n);
    std::size_t cur = 0;
    tourInit.push_back(0);
    usedInit[0] = true;
    for (std::size_t step = 1; step < n; step++) {
        double best = std::numeric_limits<double>::infinity();
        std::size_t bestv = 0;
        for (std::size_t v = 0; v < n; v++) if (!usedInit[v]) {
            double d = dist[cur][v];
            if (d < best) { best = d; bestv = v; }
        }
        tourInit.push_back(bestv);
        usedInit[bestv] = true;
        cur = bestv;
    }

    bool improved = true;
    while (improved) {
        improved = false;
        for (std::size_t i = 0; i + 2 < n; i++) {
            for (std::size_t j = i + 2; j + 1 < n; j++) {
                double before = dist[tourInit[i]][tourInit[i + 1]] + dist[tourInit[j]][tourInit[j + 1]];
                double after = dist[tourInit[i]][tourInit[j]] + dist[tourInit[i + 1]][tourInit[j + 1]];
                if (after + 1e-12 < before) {
                    std::reverse(tourInit.begin() + i + 1, tourInit.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }

    double startCost = 0.0;
    for (std::size_t i = 0; i + 1 < n; i++) startCost += dist[tourInit[i]][tourInit[i + 1]];
    startCost += dist[tourInit[n - 1]][tourInit[0]];

    bestCostGlobal = startCost;
    bestTourGlobal = tourInit;


    std::vector<bool> used(n, false);
    std::vector<std::size_t> path;
    used[0] = true;
    path.push_back(0);
     
    dfs_bb(dist, used, path, 0.0);
     
    std::cout.setf(std::ios::fixed);
    std::cout.precision(2);
    std::cout << bestCostGlobal << "\n";
    for (std::size_t i = 0; i < bestTourGlobal.size(); i++) {
        std::cout << bestTourGlobal[i] << (i + 1 < bestTourGlobal.size() ? " " : "");
    }
    std::cout << "\n";
}
