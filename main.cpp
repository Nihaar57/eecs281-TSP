// Project Identifier: 9B734EC0C043C5A836EA0EBE4BEFEA16442622C7

#include <iostream>
#include <string>
#include <getopt.h>
#include "MST.h"
#include "Vertex.h"
#include "FASTTSP.h"
#include "OPTTSP.h"

using namespace std;

enum class Mode {
    MST,
    FASTTSP,
    OPTTSP,
    NONE
};

struct Options {
    Mode mode = Mode::NONE;
    // Add future options here, e.g.:
    // int verbosity = 0;
    // std::string outputFile = "";
};

void printHelp(const char* programName) 
{
    cout << "Usage: " << programName << " -m <mode> [options]\n"
        << "\n"
        << "Solves graph problems on an Among Us-style map.\n"
        << "\n"
        << "Options:\n"
        << "  -m, --mode <mode>   Required. One of:\n"
        << "                        MST      Find the minimum spanning tree\n"
        << "                        FASTTSP  Fast (non-optimal) TSP solution\n"
        << "                        OPTTSP   Optimal TSP solution\n"
        << "  -h, --help          Print this help message and exit\n";
}

Options parseOptions(int argc, char* argv[]) 
{
    Options opts;

    // To add a new long option:
    //   1. Add an entry to `longopts` below
    //   2. Add a case in the switch statement
    //   3. Add the field to Options struct above
    const option longopts[] = {
        { "mode",  required_argument, nullptr, 'm' },
        { "help",  no_argument,       nullptr, 'h' },
        // { "verbose", no_argument,   nullptr, 'v' },  // example future flag
        { nullptr, 0,                 nullptr,  0  },  // required sentinel
    };

    int optionIndex = 0;
    int c;
    // Add new short options to the optstring below (e.g., "m:hv")
    while ((c = getopt_long(argc, argv, "m:h", longopts, &optionIndex)) != -1) 
    {
        switch (c) 
        {
            case 'm':
                if (string(optarg) == "MST")   
                {
                    opts.mode = Mode::MST;
                }    
                else if (string(optarg) == "FASTTSP")
                {
                    opts.mode = Mode::FASTTSP;
                }
                else if (string(optarg) == "OPTTSP")  
                {
                    opts.mode = Mode::OPTTSP;
                }
                else 
                {
                    cerr << "Error: unknown mode '" << optarg << "'\n" << "Valid modes: MST, FASTTSP, OPTTSP\n";
                    exit(1);
                }
                break;

            case 'h':
                printHelp(argv[0]);
                exit(0);

            // case 'v':
            //     opts.verbosity++;
            //     break;

            default:
                // getopt_long already printed an error for unknown options
                exit(1);
        }
    }

    if (opts.mode == Mode::NONE) 
    {
        cerr << "Error: --mode / -m is required\n" << "Run with -h for usage information\n";
        exit(1);
    }

    return opts;
}

int main(int argc, char* argv[]) 
{
    Options opts = parseOptions(argc, argv);

    int n; 
    cin >> n;

    vector<Vertex> vertices;

    vertices.reserve(n);
    for (int i = 0; i < n; i++)
    {
        int x, y;
        cin >> x >> y;
        vertices.emplace_back(x, y);
    }

    switch (opts.mode) 
    {
        case Mode::MST:
            runMST(vertices);
            break;
        case Mode::FASTTSP:
            runFASTTSP(vertices);
            break;
        case Mode::OPTTSP:
            runOPTTSP(vertices);
            break;
        case Mode::NONE:
            break;
    }

    return 0;
}