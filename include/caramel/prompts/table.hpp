#pragma once
// table.hpp — Table display for CLI output

#include <caramel/prompts/terminal.hpp>
#include <algorithm>
#include <string>
#include <vector>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// Table — renders a formatted ASCII table to the terminal
// ---------------------------------------------------------------------------
class Table {
public:
    Table(std::vector<std::string> headers, TerminalOutput* out = nullptr)
        : headers_(std::move(headers))
        , out_(out ? out : &default_out_)
    {}

    Table& rows(std::vector<std::vector<std::string>> r) {
        rows_ = std::move(r);
        return *this;
    }

    Table& row(std::vector<std::string> r) {
        rows_.push_back(std::move(r));
        return *this;
    }

    // Render the table (call after setting rows)
    void render() {
        if (headers_.empty()) return;

        // Compute column widths
        std::size_t ncols = headers_.size();
        std::vector<std::size_t> widths(ncols, 0);
        for (std::size_t c = 0; c < ncols; ++c) {
            widths[c] = headers_[c].size();
        }
        for (auto& row : rows_) {
            for (std::size_t c = 0; c < std::min(row.size(), ncols); ++c) {
                widths[c] = std::max(widths[c], row[c].size());
            }
        }

        // Build output
        std::string out;
        out += " ";
        // Top border
        out += border_row(widths, "+", "+", "+", "-");
        // Header
        out += cell_row(headers_, widths, ansi::bold + ansi::cyan, ansi::reset);
        // Header separator
        out += border_row(widths, "+", "+", "+", "=");
        // Data rows
        for (auto& row : rows_) {
            out += cell_row(row, widths, "", "");
        }
        // Bottom border
        out += border_row(widths, "+", "+", "+", "-");

        out_->write(out);
        out_->flush();
    }

    // Returns string representation
    std::string to_string() {
        // Redirect to string
        FakeOutput fake;
        Table tmp(headers_, &fake);
        tmp.rows_ = rows_;
        tmp.render();
        return fake.buffer;
    }

    const std::vector<std::string>& get_headers() const { return headers_; }
    const std::vector<std::vector<std::string>>& get_rows() const { return rows_; }

private:
    // Need FakeOutput forward decl — include inline here
    struct FakeOutput : TerminalOutput {
        std::string buffer;
        void write(std::string_view t) override { buffer += t; }
        void flush() override {}
    };

    std::string border_row(const std::vector<std::size_t>& widths,
                           const std::string& left,
                           const std::string& right,
                           const std::string& mid,
                           const std::string& fill) {
        std::string out = left;
        for (std::size_t c = 0; c < widths.size(); ++c) {
            for (std::size_t i = 0; i < widths[c] + 2; ++i) out += fill;
            if (c + 1 < widths.size()) out += mid;
        }
        out += right + "\n";
        return out;
    }

    std::string cell_row(const std::vector<std::string>& cells,
                         const std::vector<std::size_t>& widths,
                         const std::string& col_start,
                         const std::string& col_end) {
        std::string out = "|";
        for (std::size_t c = 0; c < widths.size(); ++c) {
            std::string cell = c < cells.size() ? cells[c] : "";
            std::size_t pad = widths[c] - cell.size();
            out += " " + col_start + cell + col_end;
            for (std::size_t i = 0; i < pad; ++i) out += " ";
            out += " |";
        }
        out += "\n";
        return out;
    }

    std::vector<std::string>              headers_;
    std::vector<std::vector<std::string>> rows_;

    StdoutOutput default_out_;
    TerminalOutput* out_;
};

// ---------------------------------------------------------------------------
// Free function
// ---------------------------------------------------------------------------
inline Table table(std::vector<std::string> headers,
                   std::vector<std::vector<std::string>> rows = {},
                   TerminalOutput* out = nullptr) {
    Table t(std::move(headers), out);
    if (!rows.empty()) t.rows(std::move(rows));
    return t;
}

} // namespace caramel::prompts
