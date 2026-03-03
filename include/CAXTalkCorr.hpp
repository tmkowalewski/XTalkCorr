#ifndef XTALKCORR_HPP
#define XTALKCORR_HPP

// C++ Includes
#include <iostream>
#include <sstream>

// ROOT Includes
#include <TFile.h>
#include <TH2D.h>
#include <TKey.h>

// CASort Includes

// Project Includes

static const std::map<std::string, int> gHistMap = {
    {"E1E2", 0}, {"E1E3", 1}, {"E1E4", 2}, {"E2E3", 3}, {"E2E4", 4}, {"E3E4", 5}};

std::map<std::string, std::array<TH2D*, 6>> LoadXTalkHistograms(TFile* inputFile)
{ // Load histograms from the input file

    // Retrieve histograms
    std::map<std::string, std::array<TH2D*, 6>> xtkHists;
    TIter nextDir(inputFile->GetListOfKeys());
    TKey* dirKey;
    int detectorCount = 0;

    while ((dirKey = (TKey*)nextDir()))
    {
        TDirectory* dir = (TDirectory*)dirKey->ReadObj();
        if (!dir->IsA()->InheritsFrom(TDirectory::Class()))
            continue;

        TIter nextHist(dir->GetListOfKeys());
        TKey* histKey;

        while ((histKey = (TKey*)nextHist()))
        {
            std::string histName = histKey->GetName();

            // Extract detector name and histogram pair name from the histogram name (e.g., "C1_xtk_E1E2")
            if (histName.find("_xtk_") != std::string::npos)
            {
                std::stringstream ss(histName);
                std::vector<std::string> tokens;
                std::string token;
                while (std::getline(ss, token, '_'))
                    tokens.push_back(token);
                std::string detectorName = tokens[0];
                std::string histPairName = tokens[2];

                if (xtkHists.find(detectorName) == xtkHists.end())
                {
                    xtkHists[detectorName] = std::array<TH2D*, 6>();
                }

                if (gHistMap.find(histPairName) != gHistMap.end())
                {
                    xtkHists[detectorName][gHistMap.at(histPairName)] = (TH2D*)histKey->ReadObj();
                }
            }
        }

        printf("[INFO] Retrieved histograms for %zu detectors in module %s:\n", xtkHists.size(), dir->GetName());
        for (const auto& pair : xtkHists)
        {
            printf("\tDetector: %s\n", pair.first.c_str());
            for (int i = 0; i < 6; ++i)
            {
                if (xtkHists[pair.first][i])
                    printf("\t\tHistogram %d: %s\n", i, xtkHists[pair.first][i]->GetName());
                else
                    printf("\t\tHistogram %d: Not found\n", i);
            }
        }
    }

    return xtkHists;
}

#endif // XTALKCORR_HPP