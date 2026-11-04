// =============================================================================
//  simulation.hpp
//
//  Runs the model from start to stop time and reports every time point to an
//  observer (for example the CSV report).
// =============================================================================
#pragma once

#include <functional>

#include "mini_anno_model.hpp"

namespace mini_anno {

/// Called once per time point with the stocks at t and the variables at t.
using StepObserver = std::function<void(const ModelStocks&, const ModelVariables&)>;

/// Key results of one run, for the console summary.
struct RunSummary {
    double finalGameResult = 0.0;      ///< 1 win, -1 loss
    double winTime = -1.0;             ///< first time Game Result = 1, -1 if never
    double monumentOrderTime = -1.0;   ///< time Start Monument fired, -1 if never
    double finalGold = 0.0;
    int boatsSunk = 0;                 ///< boats lost to pirates
    int timePoints = 0;                ///< number of time points evaluated
    int constraintAdjustments = 0;     ///< should be 0, see ModelVariables
    int nonNegativeStockAdjustments = 0;  ///< should be 0, see MiniAnnoModel
};

/// Resets the model and simulates start..stop in steps of DT (Euler).
/// The observer sees every time point, including the stop time, where STELLA
/// also evaluates the auxiliaries and flows but does not integrate further.
RunSummary runSimulation(MiniAnnoModel& model, const StepObserver& observer);

}  // namespace mini_anno
