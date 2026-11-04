// =============================================================================
//  csv_report.hpp
//
//  Writes one CSV row per reported time point with every model variable,
//  using the STELLA display names as column headers ("Boat 1 Cargo", ...):
//
//    Time | 30 stocks | 32 flows | 56 auxiliaries | 29 constants
//
//  Numbers are written with the shortest text that converts back to exactly
//  the same double, so the file can be compared bit for bit.
// =============================================================================
#pragma once

#include <cstddef>
#include <fstream>
#include <functional>
#include <string>
#include <vector>

#include "model_parameters.hpp"
#include "model_state.hpp"

namespace mini_anno {

/// One CSV column: STELLA name and how to read its value.
struct OutputColumn {
    std::string name;
    std::function<double(const ModelStocks&, const ModelVariables&, const ModelParameters&)> value;
};

/// All output columns in report order (stocks, flows, auxiliaries, constants).
std::vector<OutputColumn> buildOutputColumns();

/// Shortest decimal text that round-trips to the same double ("-0" becomes "0").
std::string formatNumber(double value);

class CsvReport {
public:
    /// Opens `path` and writes the header row.
    /// @throws std::runtime_error if the file cannot be opened
    CsvReport(const std::string& path, const ModelParameters& parameters);

    /// Writes one row for the time stored in `variables.time`.
    void writeRow(const ModelStocks& stocks, const ModelVariables& variables);

    [[nodiscard]] std::size_t columnCount() const { return columns_.size() + 1; }  // + Time
    [[nodiscard]] std::size_t rowCount() const { return rowCount_; }

private:
    std::ofstream file_;
    std::vector<OutputColumn> columns_;
    ModelParameters parameters_;
    std::size_t rowCount_ = 0;
};

}  // namespace mini_anno
