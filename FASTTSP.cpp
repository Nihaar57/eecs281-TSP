// Project Identifier: 9B734EC0C043C5A836EA0EBE4BEFEA16442622C7

#include "FASTTSP.h"
#include <vector>
#include "Vertex.h"
#include <iomanip>
#include <limits>
#include <iostream>
#include <algorithm>

using namespace std;

vector<int> fastTSPTour(const vector<Vertex>& vertices)
{
    int n = (int)vertices.size();
    vector<bool> visited(n, false);
    vector<int> tour;
    tour.reserve(n);

    visited[0] = true;
    tour.push_back(0);

    for (int i = 0; i < n - 1; i++)
    {
        int current = tour.back();
        int nearest = -1;
        double nearestDistance = numeric_limits<double>::infinity();
        for (int j = 0; j < n; j++)
        {
            if (visited[j])
            {
                continue;
            } 

            double d = dist(vertices[current], vertices[j]);
            if (d < nearestDistance)
            {
                nearestDistance = d;
                nearest = j;
            }
        }
        visited[nearest] = true;
        tour.push_back(nearest);
    }

    // 2-opt improvement
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 2; j < n; j++)
        {
            double before = dist(vertices[tour[i]], vertices[tour[i + 1]]) + dist(vertices[tour[j]], vertices[tour[(j + 1) % n]]);
            double after  = dist(vertices[tour[i]], vertices[tour[j]]) + dist(vertices[tour[i + 1]], vertices[tour[(j + 1) % n]]);
            if (after < before - 1e-10)
            {
                reverse(tour.begin() + i + 1, tour.begin() + j + 1);
            }
        }
    }

    return tour;
}

void runFASTTSP(const vector<Vertex>& vertices)
{
    vector<int> tour = fastTSPTour(vertices);
    int n = (int)vertices.size();

    double length = 0;
    for (int i = 0; i < n - 1; i++)
    {
        length += dist(vertices[tour[i]], vertices[tour[i + 1]]);
    }
    length += dist(vertices[tour[n - 1]], vertices[tour[0]]);

    cout << fixed << setprecision(2) << length << "\n";

    for (int i = 0; i < n; i++)
    {
        cout << tour[i] << " ";
    }
    cout << "\n";
}