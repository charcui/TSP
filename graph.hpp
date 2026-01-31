// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#pragma once

#include <vector>
#include <cmath>
#include <cstddef>

class Graph {
public:
    struct Point { int x, y; };
    enum Area { MED, MAIN, BORDER };

private:
    std::vector<Point> pts;
    std::vector<Area> area;

public:
    void readInput();
    std::size_t size() const { return pts.size(); }

    Area getArea(std::size_t i) const { return area[i]; }
    const std::vector<Point>& points() const { return pts; }

    double dist(std::size_t i, std::size_t j) const;
    bool allowedEdge(std::size_t i, std::size_t j) const;
    bool canBuildMST() const;
};
