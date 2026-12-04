// =============================================================================
//  model_state.hpp
//
//  ModelStocks    : the 30 stocks of the STELLA model (the state at time t).
//  ModelVariables : every flow and time-varying auxiliary computed at time t.
//
//  The four identical boat sectors are stored as arrays (index 0 = Boat 1),
//  so each boat equation is written once instead of four times.
// =============================================================================
#pragma once

#include <array>

#include "conveyor.hpp"
#include "model_parameters.hpp"

namespace mini_anno {

// -----------------------------------------------------------------------------
//  Stocks
// -----------------------------------------------------------------------------

/// Stocks of one boat sector ("Boat N ...").
struct BoatStocks {
    double resource = 0.0;  ///< 0 no boat, 1 tuna, 2 pearls, 3 driftwood (type of cargo)
    double health = 0.0;    ///< HP: 100 afloat, 0 empty slot or sunk
    double cargo = 0.0;     ///< Cargo on board, at most Cargo Limit
    double journey = 0.0;   ///< 0 harbour, 0-1 out, 1 harvest, 2-3 to market, 3 sell
    double harbour = 0.0;   ///< 0 home, 1-3 harbour came from / heading for
};

/// All stocks of the model.
struct ModelStocks {
    double randomGeneratorState = 0.0;                    ///< Park-Miller state
    double gold = 0.0;                                    ///< Gold
    double speedLevel = 0.0;                              ///< 0 or 1
    double capacityLevel = 0.0;                           ///< 0 or 1
    double elapsedTime = 0.0;                             ///< seconds, game clock
    std::array<double, kNumberOfHarbours> soldAtHarbour{};///< "Sold at Harbour 1..3", 0 or 1
    Conveyor monumentInConstruction;                      ///< conveyor, transit = Build Duration
    double monumentCompleted = 0.0;                       ///< 1 once the monument is finished
    std::array<BoatStocks, kNumberOfBoats> boats{};       ///< "Boat 1..4" sectors
    int numberOfPirates = 1;
    double lastStorm = 0.0;
    
};

// -----------------------------------------------------------------------------
//  Flows and auxiliaries
// -----------------------------------------------------------------------------

/// Flows and auxiliaries of one boat sector, computed at time t.
struct BoatVariables {
    // RANDOM PLAYER sector
    double randomNumber = 0.0;      ///< "Random Number Boat N"
    double resourceChoice = 0.0;    ///< "Boat N Resource Choice"
    double harbourChoice = 0.0;     ///< "Boat N Harbour Choice"

    // Auxiliaries of the boat sector
    double collectionRate = 0.0;    ///< "Boat N Collection Rate"   Cargo/s
    double legDistance = 0.0;       ///< "Boat N Leg Distance"      Distance
    double unitPrice = 0.0;         ///< "Boat N Unit Price"        Gold/Cargo
    double event = 0.0;             ///< "Boat N Event"  0 none, >0 storm loss, -1 pirates
    double harvest = 0.0;           ///< "Boat N Harvest"           Cargo/s
    double sale = 0.0;              ///< "Boat N Sale"              Cargo/s

    // Flows of the boat sector
    double healthChange = 0.0;      ///< "Boat N Health Change"     HP/s
    double journeyChange = 0.0;     ///< "Boat N Journey Change"    1/s
    double cargoChange = 0.0;       ///< "Boat N Cargo Change"      Cargo/s
    double harbourChange = 0.0;     ///< "Boat N Harbour Change"    1/s
    double resourceChange = 0.0;    ///< "Boat N Resource Change"   1/s
};

/// Every flow and time-varying auxiliary of the model at one time point.
struct ModelVariables {
    double time = 0.0;  ///< STELLA TIME, seconds

    // ---- RANDOM PLAYER ------------------------------------------------------
    double randomNumberPirates = 0.0;      ///< "Random Number Pirates"
    double randomNumberEvent = 0.0;
    double randomGeneratorUpdate = 0.0;    ///< flow, 1/s

    // ---- DECISION PLAN ------------------------------------------------------
    double purchaseRequest = 0.0;          ///< 0-6, see purchase_code
    double monumentRequest = 0.0;          ///< 0 or 1

    // ---- ECONOMY ------------------------------------------------------------
    double gameResult = 0.0;               ///< 1 win, -1 loss, 0 playing
    double gameActive = 0.0;               ///< 1 while the game runs
    double fleetSize = 0.0;                ///< boats afloat
    double emptySlot = 0.0;                ///< first free slot, 0 if none
    double boatPrice = 0.0;                ///< Gold
    double purchaseOrder = 0.0;            ///< accepted request, see purchase_code
    double boatSpeed = 0.0;                ///< Distance/s
    double cargoLimit = 0.0;               ///< Cargo
    double tradeIncome = 0.0;              ///< flow, Gold/s
    double purchaseSpending = 0.0;         ///< flow, Gold/s
    double monumentPayment = 0.0;          ///< flow, Gold/s
    double speedResearch = 0.0;            ///< flow, 1/s
    double speedResearch2 = 0.0;            ///< flow, 1/s
    double capacityResearch = 0.0;         ///< flow, 1/s
    double capacityResearch2 = 0.0;         ///< flow, 1/s
    double clockRate = 0.0;                ///< flow, s/s
    double lastStormVar = 0.0;

    // ---- MONUMENT -----------------------------------------------------------
    std::array<double, kNumberOfHarbours> recordSaleAtHarbour{};  ///< flows, 1/s
    double soldAtAllHarbours = 0.0;        ///< 0 or 1
    double monumentStarted = 0.0;          ///< 0 or 1
    double canStartMonument = 0.0;         ///< 0 or 1
    double startMonument = 0.0;            ///< flow into the conveyor, 1/s
    double finishMonument = 0.0;           ///< conveyor outflow, 1/s

    // ---- EVENT CALENDAR -----------------------------------------------------
    double stormHarbour = 0.0;             ///< harbour with an active storm, 0 none
    double eventHarbour = 0.0;             ///< harbour of an event this second, 0 none
    double stormOnset = 0.0;               ///< 1 in the second a storm starts
    double pirateAttack = 0.0;             ///< 1 in the second of a successful attack
    double protectedBoat = 0.0;            ///< boat spared by an attack, 0 none

    // ---- MARKETS ------------------------------------------------------------
    double featuredHarbour = 0.0;          ///< harbour paying the +50% bonus

    // ---- BOATS --------------------------------------------------------------
    std::array<BoatVariables, kNumberOfBoats> boats{};

    // ---- Diagnostics (not part of the STELLA model) -------------------------
    /// Number of times a constraint had to change a value this time step
    /// (conveyor capacity). Always 0 for this model; see README.
    int constraintAdjustments = 0;
};

}  // namespace mini_anno
