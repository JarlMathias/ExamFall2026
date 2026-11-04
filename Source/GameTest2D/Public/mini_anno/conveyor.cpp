// =============================================================================
//  conveyor.cpp
// =============================================================================
#include "conveyor.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace mini_anno {

Conveyor::Conveyor(double transitTime, double capacity, double timeStep, double initialContents)
    : capacity_(capacity), timeStep_(timeStep) {
    if (timeStep <= 0.0 || transitTime <= 0.0 || capacity <= 0.0) {
        throw std::invalid_argument("Conveyor: transit time, capacity and DT must be positive");
    }
    const double slotCount = transitTime / timeStep;
    const double roundedSlotCount = std::round(slotCount);
    if (std::abs(slotCount - roundedSlotCount) > 1e-9) {
        throw std::invalid_argument("Conveyor: transit time must be a whole multiple of DT");
    }
    const auto numberOfSlots = static_cast<std::size_t>(roundedSlotCount);
    slots_.assign(numberOfSlots, initialContents / static_cast<double>(numberOfSlots));
}

double Conveyor::contents() const {
    double total = 0.0;
    for (const double amount : slots_) {
        total += amount;
    }
    return total;
}

double Conveyor::outflowRate() const {
    return slots_.empty() ? 0.0 : slots_.front() / timeStep_;
}

double Conveyor::admissibleInflowRate(double requestedInflowRate) const {
    // Room left after the material that leaves this step has gone.
    const double roomAfterOutflow = capacity_ - (contents() - outflowRate() * timeStep_);
    return std::min(requestedInflowRate, std::max(0.0, roomAfterOutflow) / timeStep_);
}

void Conveyor::advance(double inflowRate) {
    if (slots_.empty()) {
        return;
    }
    slots_.pop_front();
    slots_.push_back(inflowRate * timeStep_);
}

}  // namespace mini_anno
