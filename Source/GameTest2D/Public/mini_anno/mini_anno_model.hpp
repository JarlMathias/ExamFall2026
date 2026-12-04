// =============================================================================
//  mini_anno_model.hpp
//
//  C++ translation of the STELLA model Mini_Anno_Prototype_8.stmx.
//
//  One simulation step follows STELLA's Euler scheme:
//    1. evaluate(t):  compute every auxiliary and flow from the stocks at t
//    2. integrate(v): stocks(t + DT) = stocks(t) + DT * (inflows - outflows)
//
//  Floating-point note: to give bit-identical results to STELLA, every
//  equation is written with the same operations in the same order as the
//  STELLA equation, and the code must be compiled WITHOUT fused multiply-add
//  contraction or fast-math (see CMakeLists.txt).
// =============================================================================
#pragma once

#include "model_parameters.hpp"
#include "model_state.hpp"

namespace mini_anno {

class MiniAnnoModel {
public:
    
    /// @throws std::invalid_argument if the settings are inconsistent
    MiniAnnoModel(const ModelParameters& parameters, const SimulationSettings& settings);

    /// Sets every stock to its STELLA initial value.
    void reset();

    /// Computes all auxiliaries and flows at `time` from the current stocks.
    [[nodiscard]] ModelVariables evaluate(double time) const;

    /// Euler step: advances every stock by one DT using flows from evaluate().
    void integrate(const ModelVariables& variables);

    [[nodiscard]] const ModelStocks& stocks() const { return stocks_; }
    [[nodiscard]] const ModelParameters& parameters() const { return parameters_; }
    [[nodiscard]] const SimulationSettings& settings() const { return settings_; }

    /// Number of times a non-negative stock had to be held at zero during
    /// integration. STELLA would then limit the outflow instead, so a
    /// non-zero value means results may differ from STELLA. Always 0 for the
    /// shipped model, because its flows are designed to land exactly on 0.
    [[nodiscard]] int nonNegativeStockAdjustments() const { return nonNegativeStockAdjustments_; }

    
private:
    ModelParameters parameters_;
    SimulationSettings settings_;
    ModelStocks stocks_;
    int nonNegativeStockAdjustments_ = 0;

    /// stock(t + DT) = stock(t) + DT * netFlow, held at zero if negative.
    double integrateNonNegativeStock(double stock, double netFlow);
    
};

}  // namespace mini_anno
