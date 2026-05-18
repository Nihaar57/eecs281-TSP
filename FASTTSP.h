// Project Identifier: 9B734EC0C043C5A836EA0EBE4BEFEA16442622C7

#pragma once
#include <vector>
#include "Vertex.h"

std::vector<int> fastTSPTour(const std::vector<Vertex>& vertices);
void runFASTTSP(const std::vector<Vertex>& vertices);