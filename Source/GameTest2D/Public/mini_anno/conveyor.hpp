// =============================================================================
//  conveyor.hpp
//
//  A STELLA conveyor stock with a constant transit time, integrated with Euler.
//
//  Timing convention (STELLA, Euler):
//    material that flows in at time T is part of the stock from T + DT until
//    T + transit time, and leaves as the outflow computed at T + transit time:
//
//        outflow(t) = inflow(t - transitTime)
//
//  The conveyor is stored as one slot per DT. The front slot holds the material
//  that leaves at the current time; new material is appended at the back.
// =============================================================================
#pragma once

#include <deque>

namespace mini_anno {

class Conveyor {
public:
    /// Empty conveyor with zero transit time (placeholder before configure()).
    Conveyor() = default;

    /// @param transitTime     time each unit spends in the conveyor (> 0)
    /// @param capacity        maximum amount the conveyor can hold (> 0)
    /// @param timeStep        simulation DT; transitTime must be a whole multiple
    /// @param initialContents spread evenly over all slots, as STELLA does
    /// @throws std::invalid_argument for inconsistent arguments
    Conveyor(double transitTime, double capacity, double timeStep, double initialContents);

    /// Current amount in the conveyor (the value of the conveyor stock).
    [[nodiscard]] double contents() const;

    /// Outflow rate leaving the conveyor at the current time (amount / DT).
    [[nodiscard]] double outflowRate() const;

    /// Largest inflow rate the capacity allows this time step.
    [[nodiscard]] double admissibleInflowRate(double requestedInflowRate) const;

    /// Euler step: the front slot leaves, `inflowRate * DT` enters at the back.
    void advance(double inflowRate);

private:
    std::deque<double> slots_;  ///< front = leaves now, back = entered last
    double capacity_ = 0.0;
    double timeStep_ = 1.0;
};

}  // namespace mini_anno
