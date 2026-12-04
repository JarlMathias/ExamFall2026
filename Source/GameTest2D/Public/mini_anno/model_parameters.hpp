// =============================================================================
//  model_parameters.hpp
//
//  Constant inputs of the Mini Anno model (STELLA file Mini_Anno_Prototype_8.stmx)
//  and the run specifications.
//
//  Every member is named after the STELLA variable it replaces, written out in
//  lowerCamelCase (STELLA "Boat Cost Step" -> boatCostStep). All quantities are
//  stored as double, exactly as STELLA stores them, so that the arithmetic in
//  the C++ model is the same IEEE-754 double arithmetic STELLA performs.
// =============================================================================
#pragma once

#include <string>
#include <vector>

namespace mini_anno {

/// Number of boat slots in the model (STELLA sectors "Boat 1" ... "Boat 4").
inline constexpr int kNumberOfBoats = 4;

/// Number of trading harbours (harbour codes 1, 2 and 3; 0 means "home").
inline constexpr int kNumberOfHarbours = 3;

/// Codes stored in the "Boat N Resource" stocks and returned by the
/// "Boat N Resource Choice" auxiliaries. STELLA keeps them as plain numbers.
namespace resource_code {
inline constexpr double kNone = 0.0;
inline constexpr double kTuna = 1.0;
inline constexpr double kPearls = 2.0;
inline constexpr double kDriftwood = 3.0;
}  // namespace resource_code

/// Purchase codes used by "Purchase Request" and "Purchase Order".
/// 1 to 4 = a boat in that slot, 5 = speed upgrade, 6 = capacity upgrade.
namespace purchase_code {
inline constexpr double kNothing = 0.0;
inline constexpr double kSpeedUpgrade = 5.0;
inline constexpr double kCapacityUpgrade = 6.0;
inline constexpr double kSpeedUpgrade2 = 7.0;
inline constexpr double kCapacityUpgrade2 = 8.0;
}  // namespace purchase_code

/// STELLA "Run Specs": Euler integration from 0 to 900 seconds with DT = 1 s.
struct SimulationSettings {
    double startTime = 0.0;   ///< seconds
    double stopTime = 900.0;  ///< seconds (keep equal to Time Limit)
    double timeStep = 1.0;    ///< DT in seconds; the journey logic assumes DT = 1
};

/// All constants of the model, grouped by the STELLA sector they live in.
struct ModelParameters {
    // ---- SCENARIO sector ----------------------------------------------------
    // "Scenario" presets the seven values below (see applyScenarioPresets).
    double scenario = 2.0;                ///< 1 sure win, 2 about 50/50, 3 sure loss
    double boatTarget = 4.0;              ///< boats the build order buys and keeps
    double monumentCost = 4550.0;         ///< Gold, paid once when construction starts
    double collectionRateTuna = 0.4;      ///< Cargo/second
    double collectionRatePearls = 0.2;    ///< Cargo/second
    double collectionRateDriftwood = 0.36;///< Cargo/second
    double baseBoatSpeed = 1.4;           ///< Distance/second before the speed upgrade
    double baseCarryingCapacity = 10.0;   ///< Cargo per boat before the capacity upgrade

    // ---- RANDOM PLAYER sector -----------------------------------------------
    double randomSeed = 1.0;              ///< same seed = same game

    // ---- DECISION PLAN sector -----------------------------------------------
    double speedTarget = 1.0;             ///< 1 buy the speed upgrade, 0 skip it
    double capacityTarget = 1.0;          ///< 1 buy the cargo upgrade, 0 skip it

    // ---- EVENT CALENDAR sector ----------------------------------------------
    double storm1Start = 180.0;           ///< seconds, storm at harbour 1
    double storm2Start = 415.0;           ///< seconds, storm at harbour 2
    double storm3Start = 700.0;           ///< seconds, storm at harbour 3
    double stormDuration = 30.0;          ///< seconds
    double pirate1Time = 360.0;           ///< seconds, pirate attack at harbour 3
    double pirate2Time = 615.0;           ///< seconds, pirate attack at harbour 1
    double stormCargoLoss = 0.5;          ///< share of cargo lost at storm onset
    double pirateSuccessChance = 0.45;    ///< probability an attack succeeds

    // ---- MARKETS sector -----------------------------------------------------
    double priceTuna = 8.0;               ///< Gold/Cargo
    double pricePearls = 18.0;            ///< Gold/Cargo
    double priceDriftwood = 10.0;         ///< Gold/Cargo

    // ---- SETTINGS sector ----------------------------------------------------
    double timeLimit = 900.0;             ///< seconds (15-minute deadline)
    double startingGold = 50.0;           ///< Gold
    double baseBoatCost = 120.0;          ///< Gold, price of a boat when none is left
    double boatCostStep = 40.0;           ///< Gold, extra price per boat owned
    double speedPrice = 120.0;            ///< Gold
    double capacityPrice = 140.0;         ///< Gold
    double buildDuration = 130.0;         ///< seconds, monument construction time
    double marketPeriod = 45.0;           ///< seconds a harbour stays featured

    /// Re-computes the seven scenario-dependent values from `scenario`,
    /// reproducing the STELLA equations
    ///   IF Scenario = 1 THEN a ELSE IF Scenario = 2 THEN b ELSE c
    void applyScenarioPresets();

    /// Convenience factory: default parameters with the presets of `scenario`
    /// and the given random seed.
    static ModelParameters forScenario(double scenario, double randomSeed);

    /// Overrides one constant by its STELLA name, like typing a number over a
    /// preset in STELLA. Case, spaces and underscores are ignored
    /// ("Boat Target", "boat_target"). Returns false for an unknown name.
    /// Setting "Scenario" does not re-apply the presets; call
    /// applyScenarioPresets() first if that is wanted.
    bool setByName(const std::string& stellaName, double value);

    /// STELLA names accepted by setByName(), in model order.
    static std::vector<std::string> parameterNames();
};

/// "Boat_1 Cargo " -> "boat_1_cargo": the form used to match STELLA names.
std::string normaliseStellaName(const std::string& name);

}  // namespace mini_anno
