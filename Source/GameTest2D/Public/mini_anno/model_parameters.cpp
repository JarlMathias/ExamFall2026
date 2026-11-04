// =============================================================================
//  model_parameters.cpp
//
//  Scenario presets of the SCENARIO sector and lookup of constants by name.
// =============================================================================
#include "model_parameters.hpp"

#include <cctype>
#include <utility>

namespace mini_anno {

namespace {

/// STELLA: IF Scenario = 1 THEN value1 ELSE IF Scenario = 2 THEN value2 ELSE value3
/// Any scenario number other than 1 or 2 falls through to the third value,
/// exactly as the nested IF does in STELLA.
double scenarioPreset(double scenario, double value1, double value2, double value3) {
    if (scenario == 1.0) {
        return value1;
    }
    if (scenario == 2.0) {
        return value2;
    }
    return value3;
}

/// STELLA name of every constant and the member that stores it.
using ParameterMember = double ModelParameters::*;
const std::vector<std::pair<std::string, ParameterMember>>& parameterTable() {
    static const std::vector<std::pair<std::string, ParameterMember>> table = {
        {"Scenario", &ModelParameters::scenario},
        {"Boat Target", &ModelParameters::boatTarget},
        {"Monument Cost", &ModelParameters::monumentCost},
        {"Collection Rate Tuna", &ModelParameters::collectionRateTuna},
        {"Collection Rate Pearls", &ModelParameters::collectionRatePearls},
        {"Collection Rate Driftwood", &ModelParameters::collectionRateDriftwood},
        {"Base Boat Speed", &ModelParameters::baseBoatSpeed},
        {"Base Carrying Capacity", &ModelParameters::baseCarryingCapacity},
        {"Random Seed", &ModelParameters::randomSeed},
        {"Speed Target", &ModelParameters::speedTarget},
        {"Capacity Target", &ModelParameters::capacityTarget},
        {"Storm 1 Start", &ModelParameters::storm1Start},
        {"Storm 2 Start", &ModelParameters::storm2Start},
        {"Storm Duration", &ModelParameters::stormDuration},
        {"Pirate 1 Time", &ModelParameters::pirate1Time},
        {"Pirate 2 Time", &ModelParameters::pirate2Time},
        {"Storm Cargo Loss", &ModelParameters::stormCargoLoss},
        {"Pirate Success Chance", &ModelParameters::pirateSuccessChance},
        {"Price Tuna", &ModelParameters::priceTuna},
        {"Price Pearls", &ModelParameters::pricePearls},
        {"Price Driftwood", &ModelParameters::priceDriftwood},
        {"Time Limit", &ModelParameters::timeLimit},
        {"Starting Gold", &ModelParameters::startingGold},
        {"Base Boat Cost", &ModelParameters::baseBoatCost},
        {"Boat Cost Step", &ModelParameters::boatCostStep},
        {"Speed Price", &ModelParameters::speedPrice},
        {"Capacity Price", &ModelParameters::capacityPrice},
        {"Build Duration", &ModelParameters::buildDuration},
        {"Market Period", &ModelParameters::marketPeriod},
    };
    return table;
}

}  // namespace

std::string normaliseStellaName(const std::string& name) {
    std::string result;
    bool pendingSeparator = false;
    for (const char character : name) {
        if (character == ' ' || character == '_' || character == '\t') {
            pendingSeparator = !result.empty();
            continue;
        }
        if (pendingSeparator) {
            result += '_';
            pendingSeparator = false;
        }
        result += static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }
    return result;
}

void ModelParameters::applyScenarioPresets() {
    boatTarget = scenarioPreset(scenario, 4.0, 4.0, 2.0);
    monumentCost = scenarioPreset(scenario, 3500.0, 4550.0, 5000.0);
    collectionRateTuna = scenarioPreset(scenario, 0.5, 0.4, 0.3);
    collectionRatePearls = scenarioPreset(scenario, 0.25, 0.2, 0.15);
    collectionRateDriftwood = scenarioPreset(scenario, 0.45, 0.36, 0.27);
    baseBoatSpeed = scenarioPreset(scenario, 1.6, 1.4, 1.2);
    baseCarryingCapacity = scenarioPreset(scenario, 12.0, 10.0, 8.0);
}

ModelParameters ModelParameters::forScenario(double scenarioNumber, double seed) {
    ModelParameters parameters;
    parameters.scenario = scenarioNumber;
    parameters.randomSeed = seed;
    parameters.applyScenarioPresets();
    return parameters;
}

bool ModelParameters::setByName(const std::string& stellaName, double value) {
    const std::string wanted = normaliseStellaName(stellaName);
    for (const auto& [name, member] : parameterTable()) {
        if (normaliseStellaName(name) == wanted) {
            this->*member = value;
            return true;
        }
    }
    return false;
}

std::vector<std::string> ModelParameters::parameterNames() {
    std::vector<std::string> names;
    for (const auto& entry : parameterTable()) {
        names.push_back(entry.first);
    }
    return names;
}

}  // namespace mini_anno
