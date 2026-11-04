// =============================================================================
//  main.cpp
//
//  Command-line front end: runs the Mini Anno model once and writes the CSV.
//
//    mini_anno [--scenario N] [--seed N] [--set NAME=VALUE ...]
//              [--interval SECONDS] [--output FILE]
// =============================================================================
#include <cmath>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "csv_report.hpp"
#include "mini_anno_model.hpp"
#include "simulation.hpp"

namespace {

struct CommandLineOptions {
    double scenario = 2.0;
    double randomSeed = 1.0;
    double reportInterval = 1.0;  ///< seconds between CSV rows
    std::string outputPath = "mini_anno_results.csv";
    std::vector<std::pair<std::string, double>> overrides;  ///< from --set, in order
    bool showHelp = false;
};

void printUsage(std::ostream& out) {
    out << "Mini Anno - C++ translation of Mini_Anno_Prototype_8.stmx\n\n"
           "Usage: mini_anno [options]\n"
           "  --scenario N        1 sure win, 2 about 50/50 (default), 3 sure loss\n"
           "  --seed N            random seed of the random player (default 1)\n"
           "  --set NAME=VALUE    override a constant by its STELLA name, applied after\n"
           "                      the scenario presets, e.g. --set \"Boat Target=2\"\n"
           "                      (repeatable; spaces or underscores both work)\n"
           "  --interval SECONDS  time between CSV rows (default 1 = every DT)\n"
           "  --output FILE       CSV file to write (default mini_anno_results.csv)\n"
           "  --help              show this text\n\n"
           "Constants that --set accepts:\n ";
    for (const std::string& name : mini_anno::ModelParameters::parameterNames()) {
        out << " \"" << name << "\"";
    }
    out << "\n";
}

/// Parses a number and rejects trailing garbage ("3x").
double parseNumber(const std::string& option, const std::string& text) {
    std::size_t charactersUsed = 0;
    double value = 0.0;
    try {
        value = std::stod(text, &charactersUsed);
    } catch (const std::exception&) {
        charactersUsed = 0;
    }
    if (charactersUsed == 0 || charactersUsed != text.size()) {
        throw std::invalid_argument("Option " + option + " expects a number, got '" + text + "'");
    }
    return value;
}

CommandLineOptions parseCommandLine(int argumentCount, char* arguments[]) {
    CommandLineOptions options;
    for (int index = 1; index < argumentCount; ++index) {
        const std::string option = arguments[index];
        if (option == "--help" || option == "-h") {
            options.showHelp = true;
            continue;
        }
        if (index + 1 >= argumentCount) {
            throw std::invalid_argument("Option " + option + " needs a value");
        }
        const std::string value = arguments[++index];
        if (option == "--scenario") {
            options.scenario = parseNumber(option, value);
        } else if (option == "--seed") {
            options.randomSeed = parseNumber(option, value);
        } else if (option == "--interval") {
            options.reportInterval = parseNumber(option, value);
        } else if (option == "--output") {
            options.outputPath = value;
        } else if (option == "--set") {
            const std::size_t equalsSign = value.find('=');
            if (equalsSign == std::string::npos) {
                throw std::invalid_argument("--set expects NAME=VALUE, got '" + value + "'");
            }
            const std::string name = value.substr(0, equalsSign);
            const double number = parseNumber(option, value.substr(equalsSign + 1));
            // Scenario and seed decide the presets, so they are taken before the rest.
            if (mini_anno::normaliseStellaName(name) == "scenario") {
                options.scenario = number;
            } else if (mini_anno::normaliseStellaName(name) == "random_seed") {
                options.randomSeed = number;
            } else {
                options.overrides.emplace_back(name, number);
            }
        } else {
            throw std::invalid_argument("Unknown option " + option);
        }
    }
    return options;
}

void printSummary(const mini_anno::RunSummary& summary, const CommandLineOptions& options,
                  const mini_anno::CsvReport& report) {
    std::cout << "Mini Anno - scenario " << options.scenario << ", seed " << options.randomSeed
              << "\n";
    if (summary.finalGameResult == 1.0) {
        std::cout << "  Result:            WIN at t = " << summary.winTime << " s\n";
    } else {
        std::cout << "  Result:            LOSS (time limit reached)\n";
    }
    if (summary.monumentOrderTime >= 0.0) {
        std::cout << "  Monument ordered:  t = " << summary.monumentOrderTime << " s\n";
    } else {
        std::cout << "  Monument ordered:  never\n";
    }
    std::cout << "  Final gold:        " << summary.finalGold << "\n"
              << "  Boats sunk:        " << summary.boatsSunk << "\n"
              << "  CSV written:       " << options.outputPath << " (" << report.rowCount()
              << " rows x " << report.columnCount() << " columns)\n";

    if (summary.constraintAdjustments > 0 || summary.nonNegativeStockAdjustments > 0) {
        std::cerr << "WARNING: a conveyor capacity or non-negative stock constraint was active ("
                  << summary.constraintAdjustments << " + " << summary.nonNegativeStockAdjustments
                  << " times). STELLA resolves these by limiting flows, so results may no longer\n"
                     "match STELLA exactly. See README, section 'STELLA semantics'.\n";
    }
}

}  // namespace

int main(int argumentCount, char* arguments[]) {
    try {
        const CommandLineOptions options = parseCommandLine(argumentCount, arguments);
        if (options.showHelp) {
            printUsage(std::cout);
            return EXIT_SUCCESS;
        }

        const mini_anno::SimulationSettings settings;  // 0 to 900 s, DT = 1 s, Euler
        auto parameters =
            mini_anno::ModelParameters::forScenario(options.scenario, options.randomSeed);
        for (const auto& [name, value] : options.overrides) {
            if (!parameters.setByName(name, value)) {
                throw std::invalid_argument("--set: unknown constant '" + name + "'");
            }
        }
        mini_anno::MiniAnnoModel model(parameters, settings);

        // Report every `stepsPerRow` time steps (always including t = start).
        const long stepsPerRow = std::lround(options.reportInterval / settings.timeStep);
        if (stepsPerRow < 1) {
            throw std::invalid_argument("--interval must be at least one DT");
        }

        mini_anno::CsvReport report(options.outputPath, parameters);
        long stepIndex = 0;
        const auto writeSelectedRows = [&](const mini_anno::ModelStocks& stocks,
                                           const mini_anno::ModelVariables& variables) {
            if (stepIndex % stepsPerRow == 0) {
                report.writeRow(stocks, variables);
            }
            ++stepIndex;
        };

        const mini_anno::RunSummary summary = mini_anno::runSimulation(model, writeSelectedRows);
        printSummary(summary, options, report);
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n\n";
        printUsage(std::cerr);
        return EXIT_FAILURE;
    }
}
