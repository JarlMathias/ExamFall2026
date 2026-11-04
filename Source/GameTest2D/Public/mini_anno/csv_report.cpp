// =============================================================================
//  csv_report.cpp
// =============================================================================
#include "csv_report.hpp"

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace mini_anno {

namespace {

using ValueFunction = std::function<double(const ModelStocks&, const ModelVariables&,
                                           const ModelParameters&)>;

/// "Boat 3 Cargo" for boatIndex 2 and suffix "Cargo".
std::string boatName(int boatIndex, const std::string& suffix) {
    return "Boat " + std::to_string(boatIndex + 1) + " " + suffix;
}

/// "Sold at Harbour 2" for harbourIndex 1 and prefix "Sold at Harbour".
std::string harbourName(const std::string& prefix, int harbourIndex) {
    return prefix + " " + std::to_string(harbourIndex + 1);
}

}  // namespace

std::vector<OutputColumn> buildOutputColumns() {
    std::vector<OutputColumn> columns;
    const auto add = [&columns](std::string name, ValueFunction value) {
        columns.push_back({std::move(name), std::move(value)});
    };
    // Short aliases keep the long list below readable.
    using S = ModelStocks;
    using V = ModelVariables;
    using P = ModelParameters;

    // ---- Stocks (30) ---------------------------------------------------------
    add("Random Generator State", [](const S& s, const V&, const P&) { return s.randomGeneratorState; });
    add("Gold", [](const S& s, const V&, const P&) { return s.gold; });
    add("Speed Level", [](const S& s, const V&, const P&) { return s.speedLevel; });
    add("Capacity Level", [](const S& s, const V&, const P&) { return s.capacityLevel; });
    add("Elapsed Time", [](const S& s, const V&, const P&) { return s.elapsedTime; });
    for (int h = 0; h < kNumberOfHarbours; ++h) {
        add(harbourName("Sold at Harbour", h),
            [h](const S& s, const V&, const P&) { return s.soldAtHarbour[h]; });
    }
    add("Monument In Construction",
        [](const S& s, const V&, const P&) { return s.monumentInConstruction.contents(); });
    add("Monument Completed", [](const S& s, const V&, const P&) { return s.monumentCompleted; });
    for (int b = 0; b < kNumberOfBoats; ++b) {
        add(boatName(b, "Resource"), [b](const S& s, const V&, const P&) { return s.boats[b].resource; });
        add(boatName(b, "Health"), [b](const S& s, const V&, const P&) { return s.boats[b].health; });
        add(boatName(b, "Cargo"), [b](const S& s, const V&, const P&) { return s.boats[b].cargo; });
        add(boatName(b, "Journey"), [b](const S& s, const V&, const P&) { return s.boats[b].journey; });
        add(boatName(b, "Harbour"), [b](const S& s, const V&, const P&) { return s.boats[b].harbour; });
    }

    // ---- Flows (32) ----------------------------------------------------------
    add("Random Generator Update", [](const S&, const V& v, const P&) { return v.randomGeneratorUpdate; });
    add("Trade Income", [](const S&, const V& v, const P&) { return v.tradeIncome; });
    add("Purchase Spending", [](const S&, const V& v, const P&) { return v.purchaseSpending; });
    add("Monument Payment", [](const S&, const V& v, const P&) { return v.monumentPayment; });
    add("Speed Research", [](const S&, const V& v, const P&) { return v.speedResearch; });
    add("Capacity Research", [](const S&, const V& v, const P&) { return v.capacityResearch; });
    add("Clock Rate", [](const S&, const V& v, const P&) { return v.clockRate; });
    for (int h = 0; h < kNumberOfHarbours; ++h) {
        add(harbourName("Record Sale at Harbour", h),
            [h](const S&, const V& v, const P&) { return v.recordSaleAtHarbour[h]; });
    }
    add("Start Monument", [](const S&, const V& v, const P&) { return v.startMonument; });
    add("Finish Monument", [](const S&, const V& v, const P&) { return v.finishMonument; });
    for (int b = 0; b < kNumberOfBoats; ++b) {
        add(boatName(b, "Resource Change"), [b](const S&, const V& v, const P&) { return v.boats[b].resourceChange; });
        add(boatName(b, "Health Change"), [b](const S&, const V& v, const P&) { return v.boats[b].healthChange; });
        add(boatName(b, "Cargo Change"), [b](const S&, const V& v, const P&) { return v.boats[b].cargoChange; });
        add(boatName(b, "Journey Change"), [b](const S&, const V& v, const P&) { return v.boats[b].journeyChange; });
        add(boatName(b, "Harbour Change"), [b](const S&, const V& v, const P&) { return v.boats[b].harbourChange; });
    }

    // ---- Auxiliaries that change during the run (56) ---------------------------
    for (int b = 0; b < kNumberOfBoats; ++b) {
        add("Random Number Boat " + std::to_string(b + 1),
            [b](const S&, const V& v, const P&) { return v.boats[b].randomNumber; });
    }
    add("Random Number Pirates", [](const S&, const V& v, const P&) { return v.randomNumberPirates; });
    for (int b = 0; b < kNumberOfBoats; ++b) {
        add(boatName(b, "Resource Choice"), [b](const S&, const V& v, const P&) { return v.boats[b].resourceChoice; });
        add(boatName(b, "Harbour Choice"), [b](const S&, const V& v, const P&) { return v.boats[b].harbourChoice; });
    }
    add("Purchase Request", [](const S&, const V& v, const P&) { return v.purchaseRequest; });
    add("Monument Request", [](const S&, const V& v, const P&) { return v.monumentRequest; });
    add("Fleet Size", [](const S&, const V& v, const P&) { return v.fleetSize; });
    add("Empty Slot", [](const S&, const V& v, const P&) { return v.emptySlot; });
    add("Boat Price", [](const S&, const V& v, const P&) { return v.boatPrice; });
    add("Purchase Order", [](const S&, const V& v, const P&) { return v.purchaseOrder; });
    add("Boat Speed", [](const S&, const V& v, const P&) { return v.boatSpeed; });
    add("Cargo Limit", [](const S&, const V& v, const P&) { return v.cargoLimit; });
    add("Game Result", [](const S&, const V& v, const P&) { return v.gameResult; });
    add("Game Active", [](const S&, const V& v, const P&) { return v.gameActive; });
    add("Sold at All Harbours", [](const S&, const V& v, const P&) { return v.soldAtAllHarbours; });
    add("Monument Started", [](const S&, const V& v, const P&) { return v.monumentStarted; });
    add("Can Start Monument", [](const S&, const V& v, const P&) { return v.canStartMonument; });
    add("Storm Harbour", [](const S&, const V& v, const P&) { return v.stormHarbour; });
    add("Event Harbour", [](const S&, const V& v, const P&) { return v.eventHarbour; });
    add("Storm Onset", [](const S&, const V& v, const P&) { return v.stormOnset; });
    add("Pirate Attack", [](const S&, const V& v, const P&) { return v.pirateAttack; });
    add("Protected Boat", [](const S&, const V& v, const P&) { return v.protectedBoat; });
    add("Featured Harbour", [](const S&, const V& v, const P&) { return v.featuredHarbour; });
    for (int b = 0; b < kNumberOfBoats; ++b) {
        add(boatName(b, "Unit Price"), [b](const S&, const V& v, const P&) { return v.boats[b].unitPrice; });
        add(boatName(b, "Event"), [b](const S&, const V& v, const P&) { return v.boats[b].event; });
        add(boatName(b, "Harvest"), [b](const S&, const V& v, const P&) { return v.boats[b].harvest; });
        add(boatName(b, "Collection Rate"), [b](const S&, const V& v, const P&) { return v.boats[b].collectionRate; });
        add(boatName(b, "Leg Distance"), [b](const S&, const V& v, const P&) { return v.boats[b].legDistance; });
        add(boatName(b, "Sale"), [b](const S&, const V& v, const P&) { return v.boats[b].sale; });
    }

    // ---- Constants (29), repeated on every row so each file documents its run --
    add("Scenario", [](const S&, const V&, const P& p) { return p.scenario; });
    add("Boat Target", [](const S&, const V&, const P& p) { return p.boatTarget; });
    add("Monument Cost", [](const S&, const V&, const P& p) { return p.monumentCost; });
    add("Collection Rate Tuna", [](const S&, const V&, const P& p) { return p.collectionRateTuna; });
    add("Collection Rate Pearls", [](const S&, const V&, const P& p) { return p.collectionRatePearls; });
    add("Collection Rate Driftwood", [](const S&, const V&, const P& p) { return p.collectionRateDriftwood; });
    add("Base Boat Speed", [](const S&, const V&, const P& p) { return p.baseBoatSpeed; });
    add("Base Carrying Capacity", [](const S&, const V&, const P& p) { return p.baseCarryingCapacity; });
    add("Random Seed", [](const S&, const V&, const P& p) { return p.randomSeed; });
    add("Speed Target", [](const S&, const V&, const P& p) { return p.speedTarget; });
    add("Capacity Target", [](const S&, const V&, const P& p) { return p.capacityTarget; });
    add("Storm 1 Start", [](const S&, const V&, const P& p) { return p.storm1Start; });
    add("Storm 2 Start", [](const S&, const V&, const P& p) { return p.storm2Start; });
    add("Storm Duration", [](const S&, const V&, const P& p) { return p.stormDuration; });
    add("Pirate 1 Time", [](const S&, const V&, const P& p) { return p.pirate1Time; });
    add("Pirate 2 Time", [](const S&, const V&, const P& p) { return p.pirate2Time; });
    add("Storm Cargo Loss", [](const S&, const V&, const P& p) { return p.stormCargoLoss; });
    add("Pirate Success Chance", [](const S&, const V&, const P& p) { return p.pirateSuccessChance; });
    add("Price Tuna", [](const S&, const V&, const P& p) { return p.priceTuna; });
    add("Price Pearls", [](const S&, const V&, const P& p) { return p.pricePearls; });
    add("Price Driftwood", [](const S&, const V&, const P& p) { return p.priceDriftwood; });
    add("Time Limit", [](const S&, const V&, const P& p) { return p.timeLimit; });
    add("Starting Gold", [](const S&, const V&, const P& p) { return p.startingGold; });
    add("Base Boat Cost", [](const S&, const V&, const P& p) { return p.baseBoatCost; });
    add("Boat Cost Step", [](const S&, const V&, const P& p) { return p.boatCostStep; });
    add("Speed Price", [](const S&, const V&, const P& p) { return p.speedPrice; });
    add("Capacity Price", [](const S&, const V&, const P& p) { return p.capacityPrice; });
    add("Build Duration", [](const S&, const V&, const P& p) { return p.buildDuration; });
    add("Market Period", [](const S&, const V&, const P& p) { return p.marketPeriod; });

    return columns;
}

std::string formatNumber(double value) {
    if (value == 0.0) {
        return "0";  // also prints negative zero (e.g. -0 / DT) as 0, like STELLA
    }
    // 15 significant digits is enough for most values ("0.4" stays "0.4");
    // fall back to 17 digits, which always round-trips an IEEE-754 double.
    char buffer[32];
    std::snprintf(buffer, sizeof buffer, "%.15g", value);
    if (std::strtod(buffer, nullptr) != value) {
        std::snprintf(buffer, sizeof buffer, "%.17g", value);
    }
    return buffer;
}

CsvReport::CsvReport(const std::string& path, const ModelParameters& parameters)
    : file_(path), columns_(buildOutputColumns()), parameters_(parameters) {
    if (!file_) {
        throw std::runtime_error("Cannot open output file: " + path);
    }
    file_ << "Time";
    for (const OutputColumn& column : columns_) {
        file_ << ',' << column.name;  // STELLA names contain no commas or quotes
    }
    file_ << '\n';
}

void CsvReport::writeRow(const ModelStocks& stocks, const ModelVariables& variables) {
    file_ << formatNumber(variables.time);
    for (const OutputColumn& column : columns_) {
        file_ << ',' << formatNumber(column.value(stocks, variables, parameters_));
    }
    file_ << '\n';
    ++rowCount_;
}

}  // namespace mini_anno
