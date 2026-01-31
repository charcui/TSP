// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "graph.hpp"
#include <iostream>

static Graph::Area computeArea(int x, int y) {
    if (x == 0 || y == 0) return Graph::BORDER;
    if (x < 0 && y < 0) return Graph::MED;
    return Graph::MAIN;
}

void Graph::readInput() {
    std::size_t n;
    std::cin >> n;

    pts.resize(n);
    area.resize(n);

    for (std::size_t i = 0; i < n; i++) {
        std::cin >> pts[i].x >> pts[i].y;
        area[i] = computeArea(pts[i].x, pts[i].y);
    }
}

double Graph::dist(std::size_t i, std::size_t j) const {
    double dx = double(pts[i].x) - double(pts[j].x);
    double dy = double(pts[i].y) - double(pts[j].y);
    return std::sqrt(dx * dx + dy * dy);
}

bool Graph::allowedEdge(std::size_t i, std::size_t j) const {
    Area a = area[i];
    Area b = area[j];
    if (a == b) return true;
    if (a == BORDER || b == BORDER) return true;
    return false;
}

bool Graph::canBuildMST() const {
    bool hasMain = false;
    bool hasMed = false;
    bool hasBorder = false;

    for (Area a : area) {
        if (a == MAIN) hasMain = true;
        else if (a == MED) hasMed = true;
        else hasBorder = true;
    }

    if (hasMain && hasMed && !hasBorder) return false;
    return true;
}
