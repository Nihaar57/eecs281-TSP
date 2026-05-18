// Project Identifier: 9B734EC0C043C5A836EA0EBE4BEFEA16442622C7

#include "OPTTSP.h"
#include "FASTTSP.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <numeric>
#include <algorithm>

using namespace std;

static vector<vector<double>> distMatrix;
static vector<int> bestTour;
static double bestCost;
static int numVertices;

double mstCostOfRemaining(const vector<int>& path, size_t permLength) 
{
    int n = (int)path.size();
    int subSize = n - (int)permLength;
    if (subSize < 2)
    {
        return 0;
    }

    vector<double> minDist(subSize, numeric_limits<double>::infinity());
    vector<bool> inMST(subSize, false);

    minDist[0] = 0;
   
    for (int i = 0; i < subSize; i++)
    {
        int u = -1;
        for (int j = 0; j < subSize; j++)
        {
            if (inMST[j])
            {
                continue;
            }
            else
            {
                if (u == -1 || minDist[j] < minDist[u])
                {
                    u = j;
                }
            }
        }
        
        inMST[u] = true;

        for (int k = 0; k < subSize; k++)
        {
            if (!inMST[k])
            {
                int uVertex = path[permLength + u];
                int kVertex = path[permLength + k];
                double d = distMatrix[uVertex][kVertex];
                if (d < minDist[k])
                {
                    minDist[k] = d;
                }
            }
        }
    }

    double total = 0;
    for (int i = 0; i < subSize; i++)
    {
        total += minDist[i];
    }
    return total;
}

bool promising(const vector<int>& path, size_t permLength, double currentCost) 
{
    size_t k = path.size() - permLength;
    
    if (k <= 4)
    {
        return currentCost < bestCost;
    }

    if (currentCost >= bestCost)
    {
        return false; 
    }

    double connectEnd = numeric_limits<double>::infinity();
    double connectStart = numeric_limits<double>::infinity();

    for (size_t i = permLength; i < path.size(); i++)
    {
        double dEnd = distMatrix[path[permLength - 1]][path[i]];
        double dStart = distMatrix[path[0]][path[i]];
        if (dEnd < connectEnd)
        {
            connectEnd   = dEnd;
        }
        if (dStart < connectStart)
        {
            connectStart = dStart;
        } 
    }

    if (currentCost + connectEnd + connectStart >= bestCost)
    {
        return false;
    }

    double lower = currentCost + connectEnd + connectStart;

    lower += mstCostOfRemaining(path, permLength);

    return lower < bestCost;
}

void genPerms(vector<int>& path, size_t permLength, double currentCost) {
    if (permLength == path.size()) 
    {
        double total = currentCost + distMatrix[path.back()][path[0]];
        if (total < bestCost) 
        {
            bestCost = total;
            bestTour = path;
        }
        return;
    }

    if (!promising(path, permLength, currentCost))
    {
        return;
    } 

    sort(path.begin() + permLength, path.end(), [&](int a, int b) 
    {
        return distMatrix[path[permLength - 1]][a] < distMatrix[path[permLength - 1]][b];
    });

    for (size_t i = permLength; i < path.size(); ++i) 
    {
        swap(path[permLength], path[i]);
        double newCost = currentCost + distMatrix[path[permLength - 1]][path[permLength]];
        genPerms(path, permLength + 1, newCost);
        swap(path[permLength], path[i]);
    }
}

void runOPTTSP(const vector<Vertex>& vertices) {
    numVertices = (int)vertices.size();

    distMatrix.assign(numVertices, vector<double>(numVertices, 0));

    for (int i = 0; i < numVertices; i++)
    {
        distMatrix[i][i] = 0;
        for (int j = i + 1; j < numVertices; j++)
        {
            double d = dist(vertices[i], vertices[j]);
            distMatrix[i][j] = d;
            distMatrix[j][i] = d;
        }
    }

    bestTour = fastTSPTour(vertices);

    vector<int> path = bestTour;
    
    bestCost = 0;
    for (int i = 0; i < numVertices - 1; i++)
    {
        bestCost += distMatrix[bestTour[i]][bestTour[i + 1]];
    }
    bestCost += distMatrix[bestTour.back()][bestTour[0]];

    genPerms(path, 1, 0.0);

    cout << fixed << setprecision(2) << bestCost << "\n";
    
    for (int i = 0; i < numVertices; i++)
    {
        cout << bestTour[i] << " ";
    }
    cout << "\n";
}