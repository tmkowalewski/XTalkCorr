// C++ Standard Includes

// ROOT Includes

// CASort Includes
#include <CASort/CACrosstalkCorrection.hpp>

// Project Includes
#include "CAXTalkCorr.hpp"

// Histogram mapping: E1E2->0, E1E3->1, E1E4->2, E2E3->3, E2E4->4, E3E4->5

int main(int argc, char* argv[])
{
    // Intro
    std::cout << "Starting XTalkCorr..." << std::endl;
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <histogram_file> <output_file>" << std::endl;
        return 1;
    }
    std::string histFileName = argv[1];
    std::string outputFileName = argv[2];

    // Load histograms
    auto histFile = TFile::Open(histFileName.c_str());
    if (!histFile || histFile->IsZombie())
    {
        std::cerr << "Error opening file: " << histFileName << std::endl;
        return 1;
    }
    auto xtkHists = LoadXTalkHistograms(histFile);

    // Build crosstalk matrices from histograms
    std::vector<TMatrixD> xtalkMatrices;
    for (const auto& [det, histArray] : xtkHists)
    {
        try
        {
            auto xtalkMatrix = CACrosstalkCorrection::BuildCrosstalkMatrix(histArray);
            xtalkMatrices.push_back(xtalkMatrix);
            printf("[INFO] Built crosstalk matrix for detector %s:\n", det.c_str());
            xtalkMatrix.Print();
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error processing detector " << det << ": " << e.what() << std::endl;
        }
    }

    histFile->Close();
    delete histFile;

    // Write crosstalk matrices to output file
    CACrosstalkCorrection::WriteCrosstalkMatrices(outputFileName, xtalkMatrices);

    auto mats = CACrosstalkCorrection::MakeCorrections(outputFileName);
    printf("[INFO] Generated crosstalk correction functions:\n");
    auto testEnergies = std::array<double, 4>{4500.0, 511.0, 0.0, 0.0};
    auto correctedEnergies = mats[0](testEnergies);
    auto testSum = testEnergies[0] + testEnergies[1] + testEnergies[2] + testEnergies[3];
    auto corrSum = correctedEnergies[0] + correctedEnergies[1] + correctedEnergies[2] + correctedEnergies[3];
    printf("Sum: %f, Corr: %f\n", testSum, corrSum);

    return 0;
}