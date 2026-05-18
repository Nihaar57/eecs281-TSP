// Project Identifier: 9B734EC0C043C5A836EA0EBE4BEFEA16442622C7

#pragma once
#include <cmath>
#include <vector>

enum class Zone { LAB, DECON, OUTER };

struct Vertex {
    int x, y;
    Zone zone;

    Vertex(int x, int y) : x(x), y(y) 
    {
        if (x < 0 && y < 0)
        {
            zone = Zone::LAB;
        }
        else if (x <= 0 && y <= 0)
        {
            zone = Zone::DECON;
        }
        else
        {
            zone = Zone::OUTER;
        }
    }
};

inline double dist(const Vertex& a, const Vertex& b) 
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

inline double distSq(const Vertex& a, const Vertex& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return dx*dx + dy*dy;
}

inline bool canConnect(const Vertex& a, const Vertex& b) 
{
    return !((a.zone == Zone::LAB && b.zone == Zone::OUTER) || (a.zone == Zone::OUTER && b.zone == Zone::LAB));
}