#pragma once
// progress.hpp — Progress bar

#include <caramel/prompts/terminal.hpp>
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <string>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// ProgressBar
// ---------------------------------------------------------------------------
class ProgressBar {
public:
    explicit ProgressBar(std::string label,
                         std::size_t total,
                         TerminalOutput* out = nullptr)
        : label_(std::move(label))
        , total_(total)
        , out_(out ? out : &default_out_)
    {}

    ProgressBar& width(std::size_t w)   { width_ = w;    return *this; }
    ProgressBar& hint(std::string h)    { hint_  = std::move(h); return *this; }
    ProgressBar& fill_char(char c)      { fill_  = c;    return *this; }
    ProgressBar& empty_char(char c)     { empty_ = c;    return *this; }

    // Advance by step
    void advance(std::size_t step = 1) {
        current_ = std::min(current_ + step, total_);
        render();
    }

    // Set absolute value
    void set(std::size_t value) {
        current_ = std::min(value, total_);
        render();
    }

    // Finish the progress bar
    void finish() {
        current_ = total_;
        render();
        std::string line;
        line += "\n";
        line += ansi::green + std::string("+ ") + ansi::reset + label_ + " -- done\n";
        out_->write(line);
        out_->flush();
    }

    // Start (shows initial 0% bar)
    void start() {
        current_ = 0;
        render();
    }

    std::size_t current() const { return current_; }
    std::size_t total()   const { return total_; }
    double percent() const {
        if (total_ == 0) return 100.0;
        return 100.0 * static_cast<double>(current_) / static_cast<double>(total_);
    }

    // Iterate with a callback: each call to advance is automatic
    template <typename Fn>
    void each(std::size_t items, Fn&& fn) {
        total_ = items;
        current_ = 0;
        start();
        for (std::size_t i = 0; i < items; ++i) {
            fn(i);
            advance();
        }
        finish();
    }

    const std::string& label() const { return label_; }

private:
    void render() {
        double pct = percent();
        std::size_t filled = static_cast<std::size_t>(pct / 100.0 * width_);
        filled = std::min(filled, width_);

        std::string out;
        out += ansi::erase_line();
        out += " ";
        out += ansi::bold + label_ + ansi::reset + " ";
        out += ansi::cyan + "[" + ansi::reset;
        out += ansi::green + std::string(filled, fill_) + ansi::reset;
        out += std::string(width_ - filled, empty_);
        out += ansi::cyan + "]" + ansi::reset;
        out += " " + std::to_string(static_cast<int>(pct)) + "%";
        out += " (" + std::to_string(current_) + "/" + std::to_string(total_) + ")";
        out_->write(out);
        out_->flush();
    }

    std::string   label_;
    std::size_t   total_{100};
    std::size_t   current_{0};
    std::size_t   width_{40};
    char          fill_{'#'};
    char          empty_{'-'};
    std::optional<std::string> hint_;

    StdoutOutput default_out_;
    TerminalOutput* out_;
};

// ---------------------------------------------------------------------------
// Free function
// ---------------------------------------------------------------------------
inline ProgressBar progress(std::string label,
                             std::size_t total,
                             TerminalOutput* out = nullptr) {
    return ProgressBar(std::move(label), total, out);
}

} // namespace caramel::prompts
