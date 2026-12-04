// =============================================================================
//  simulation_stepper.h
//
//  Runs the Mini Anno model ONE time step per call, so a host application
//  (for example an Unreal Engine game loop) can drive it incrementally.
//
//  Each call to step() produces exactly what one CSV row of runSimulation()
//  contains: the stocks at time t and the flows/auxiliaries evaluated at t.
//  After the snapshot is taken the model is integrated to t + DT, except on
//  the last time point (stop time), which STELLA also does not integrate past.
//
//  No Unreal types are used here; the header is plain standard C++.
// =============================================================================
#pragma once

#include <array>

#include "mini_anno_model.hpp"

namespace mini_anno {

/// What a boat is doing, derived from its Journey stock.
enum class BoatPhase {
    NoBoat = 0,          ///< empty slot or sunk
    InHarbour = 1,       ///< journey = 0
    SailingOut = 2,      ///< 0 < journey < 1, harbour -> resource site
    Harvesting = 3,      ///< journey = 1, at the resource site
    SailingToMarket = 4, ///< 2 <= journey < 3, resource site -> harbour
    Selling = 5          ///< journey = 3, at the harbour
};

/// State of one boat slot at one time point.
struct BoatSnapshot {
    BoatPhase phase = BoatPhase::NoBoat;
    /// Progress along the current leg, 0..1. SailingOut: harbour -> resource site.
    /// SailingToMarket: resource site -> harbour. Harvesting/Selling = 1, InHarbour = 0.
    double legProgress = 0.0;
    double legDistance = 0.0;       ///< length of the current leg in distance units
    double distanceAlongLeg = 0.0;  ///< legProgress * legDistance

    double resource = 0.0;  ///< 0 none, 1 tuna, 2 pearls, 3 driftwood
    double health = 0.0;    ///< 0 = empty slot / sunk, 100 = afloat
    double cargo = 0.0;
    double journey = 0.0;   ///< 0 harbour, 0-1 out, 1 harvest, 2-3 to market, 3 sell
    double harbour = 0.0;   ///< 0 home, 1-3
    double event = 0.0;     ///< 0 none, >0 storm cargo loss share, -1 pirates
    double harvest = 0.0;   ///< cargo/s collected this step
    double sale = 0.0;      ///< cargo/s sold this step
};

/// Compact, copyable view of the model at one time point.
struct StepSnapshot {
    long stepIndex = 0;     ///< 0 for t = start
    double time = 0.0;      ///< seconds
    bool finished = false;  ///< true on the last time point (and every call after)

    double gameResult = 0.0;  ///< 1 win, -1 loss, 0 still playing
    bool gameActive = false;

    double gold = 0.0;
    double speedLevel = 0.0;
    double capacityLevel = 0.0;
    double fleetSize = 0.0;
    double boatPrice = 0.0;
    double boatSpeed = 0.0;
    double cargoLimit = 0.0;

    double tradeIncome = 0.0;     ///< gold/s this step
    double purchaseOrder = 0.0;   ///< 0 nothing, 1-4 boat slot, 5 speed, 6 capacity

    std::array<double, kNumberOfHarbours> soldAtHarbour{};
    double monumentInConstruction = 0.0;
    double monumentCompleted = 0.0;

    double featuredHarbour = 0.0;
    double stormHarbour = 0.0;    ///< harbour with an active storm, 0 none
    double stormOnset = 0.0;      ///< 1 in the second a storm starts
    double pirateAttack = 0.0;    ///< 1 in the second of a successful attack
    double eventHarbour = 0.0;

    std::array<BoatSnapshot, kNumberOfBoats> boats{};
};

/// Builds a snapshot from the stocks at t and the variables evaluated at t.
StepSnapshot makeSnapshot(long stepIndex, bool finished, const ModelStocks& stocks,
                          const ModelVariables& variables);

class SteppedSimulation {
public:
    /// @throws std::invalid_argument if the settings are inconsistent
    SteppedSimulation(const ModelParameters& parameters, const SimulationSettings& settings);

    /// Back to t = start with the initial stocks.
    void reset();

    /// Reports the current time point and advances the model by one DT.
    /// Once finished() is true, further calls return the final snapshot again
    /// and do not change the model.
    StepSnapshot step();

    [[nodiscard]] bool finished() const { return nextStep_ > numberOfSteps_; }
    [[nodiscard]] long stepsTaken() const { return nextStep_; }
    [[nodiscard]] long lastStepIndex() const { return numberOfSteps_; }

    /// Full-detail access for debugging or richer UIs (stocks at the NEXT time
    /// point to report, and all variables of the last reported time point).
    [[nodiscard]] const MiniAnnoModel& model() const { return model_; }
    [[nodiscard]] const ModelVariables& lastVariables() const { return lastVariables_; }

private:
    MiniAnnoModel model_;
    long numberOfSteps_ = 0;
    long nextStep_ = 0;
    ModelVariables lastVariables_;
    StepSnapshot lastSnapshot_;
};

}  // namespace mini_anno
