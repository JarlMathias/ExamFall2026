// =============================================================================
//  simulation.cpp
// =============================================================================
#include "simulation.hpp"

#include <cmath>

namespace mini_anno {

RunSummary runSimulation(MiniAnnoModel& model, const StepObserver& observer) {
    model.reset();
    const SimulationSettings& settings = model.settings();

    // Time is computed from the step counter (not accumulated) so it never drifts.
    const auto numberOfSteps = static_cast<long>(
        std::llround((settings.stopTime - settings.startTime) / settings.timeStep));

    RunSummary summary;
    for (long step = 0; step <= numberOfSteps; ++step) {
        const double time = settings.startTime + static_cast<double>(step) * settings.timeStep;
        const ModelVariables variables = model.evaluate(time);

        if (observer) {
            observer(model.stocks(), variables);
        }

        // Bookkeeping for the console summary.
        if (summary.winTime < 0.0 && variables.gameResult == 1.0) {
            summary.winTime = time;
        }
        if (summary.monumentOrderTime < 0.0 && variables.startMonument > 0.0) {
            summary.monumentOrderTime = time;
        }
        for (const BoatVariables& boat : variables.boats) {
            if (boat.healthChange < 0.0) {
                ++summary.boatsSunk;
            }
        }
        summary.constraintAdjustments += variables.constraintAdjustments;
        summary.finalGameResult = variables.gameResult;
        summary.finalGold = model.stocks().gold;
        ++summary.timePoints;

        // STELLA does not integrate past the stop time.
        if (step < numberOfSteps) {
            model.integrate(variables);
        }
    }
    summary.nonNegativeStockAdjustments = model.nonNegativeStockAdjustments();
    return summary;
}

}  // namespace mini_anno
