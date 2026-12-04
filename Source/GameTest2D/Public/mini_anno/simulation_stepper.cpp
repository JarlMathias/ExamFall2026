// =============================================================================
//  simulation_stepper.cpp
// =============================================================================
#include "simulation_stepper.h"

#include <cmath>

namespace mini_anno {

StepSnapshot makeSnapshot(long stepIndex, bool finished, const ModelStocks& stocks,
                          const ModelVariables& variables) {
    StepSnapshot snap;
    snap.stepIndex = stepIndex;
    snap.time = variables.time;
    snap.finished = finished;

    snap.gameResult = variables.gameResult;
    snap.gameActive = variables.gameActive == 1.0;

    snap.gold = stocks.gold;
    snap.speedLevel = stocks.speedLevel;
    snap.capacityLevel = stocks.capacityLevel;
    snap.fleetSize = variables.fleetSize;
    snap.boatPrice = variables.boatPrice;
    snap.boatSpeed = variables.boatSpeed;
    snap.cargoLimit = variables.cargoLimit;

    snap.tradeIncome = variables.tradeIncome;
    snap.purchaseOrder = variables.purchaseOrder;

    snap.soldAtHarbour = stocks.soldAtHarbour;
    snap.monumentInConstruction = stocks.monumentInConstruction.contents();
    snap.monumentCompleted = stocks.monumentCompleted;

    snap.featuredHarbour = variables.featuredHarbour;
    snap.stormHarbour = variables.stormHarbour;
    snap.stormOnset = variables.stormOnset;
    snap.pirateAttack = variables.pirateAttack;
    snap.eventHarbour = variables.eventHarbour;

    for (int b = 0; b < kNumberOfBoats; ++b) {
        BoatSnapshot& out = snap.boats[b];
        const BoatStocks& in = stocks.boats[b];
        const BoatVariables& flow = variables.boats[b];
        out.resource = in.resource;
        out.health = in.health;
        out.cargo = in.cargo;
        out.journey = in.journey;
        out.harbour = in.harbour;
        out.event = flow.event;
        out.harvest = flow.harvest;
        out.sale = flow.sale;

        // Position along the route. The sailing step lands exactly on 1 and 3,
        // so the exact comparisons below are safe (same as the model itself).
        if (in.health <= 0.0) {
            out.phase = BoatPhase::NoBoat;
            out.legProgress = 0.0;
        } else if (in.journey == 0.0) {
            out.phase = BoatPhase::InHarbour;
            out.legProgress = 0.0;
        } else if (in.journey < 1.0) {
            out.phase = BoatPhase::SailingOut;
            out.legProgress = in.journey;
        } else if (in.journey < 2.0) {
            out.phase = BoatPhase::Harvesting;
            out.legProgress = 1.0;
        } else if (in.journey < 3.0) {
            out.phase = BoatPhase::SailingToMarket;
            out.legProgress = in.journey - 2.0;
        } else {
            out.phase = BoatPhase::Selling;
            out.legProgress = 1.0;
        }
        out.legDistance = flow.legDistance;
        out.distanceAlongLeg = out.legProgress * flow.legDistance;
    }
    return snap;
}

SteppedSimulation::SteppedSimulation(const ModelParameters& parameters,
                                     const SimulationSettings& settings)
    : model_(parameters, settings) {
    reset();
}

void SteppedSimulation::reset() {
    model_.reset();
    const SimulationSettings& settings = model_.settings();
    // Same step count as runSimulation(): time comes from the counter, never accumulated.
    numberOfSteps_ =
        static_cast<long>(std::llround((settings.stopTime - settings.startTime) / settings.timeStep));
    nextStep_ = 0;
    lastVariables_ = ModelVariables{};
    lastSnapshot_ = StepSnapshot{};
}

StepSnapshot SteppedSimulation::step() {
    if (finished()) {
        return lastSnapshot_;
    }

    const SimulationSettings& settings = model_.settings();
    const long stepIndex = nextStep_;
    const double time = settings.startTime + static_cast<double>(stepIndex) * settings.timeStep;

    lastVariables_ = model_.evaluate(time);
    const bool isLastPoint = (stepIndex == numberOfSteps_);
    lastSnapshot_ = makeSnapshot(stepIndex, isLastPoint, model_.stocks(), lastVariables_);

    // STELLA does not integrate past the stop time.
    if (!isLastPoint) {
        model_.integrate(lastVariables_);
    }
    ++nextStep_;
    return lastSnapshot_;
}

}  // namespace mini_anno
