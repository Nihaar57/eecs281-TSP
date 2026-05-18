// Project Identifier: 9B734EC0C043C5A836EA0EBE4BEFEA16442622C7

#include "MST.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

void runMST(const std::vector<Vertex>& vertices) 
{
    int n = (int)vertices.size();

    vector<double> minDist(n, numeric_limits<double>::infinity());
    vector<bool> inMST(n, false);
    vector<int> parent(n, -1);

   minDist[0] = 0;
   
   for (int i = 0; i < n; i++)
   {
        int u = -1;
        for (int j = 0; j < n; j++)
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

        for (int k = 0; k < n; k++)
        {
            if (!inMST[k] && canConnect(vertices[u], vertices[k]))
            {
                double d = dist(vertices[u], vertices[k]);
                if (d < minDist[k])
                {
                    minDist[k] = d;
                    parent[k] = u;
                }
            }
        }
   }

   for (int i = 1; i < n; i++)
   {
        if (minDist[i] == numeric_limits<double>::infinity())
        {
            cerr << "Cannot construct MST\n";
            exit(1);
        }
   }

   double totalWeight = 0; 
   for (int i = 0; i < n; i++)
   {
        totalWeight += minDist[i];
   }

   cout << fixed << setprecision(2) << totalWeight << "\n";
   for (int i = 1; i < n; i++)
   {
        int a = min(i, parent[i]);
        int b = max(i, parent[i]);
        cout << a << " " << b << "\n";
   }
}