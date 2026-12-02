#pragma once
// select.hpp — Single-select menu prompt

#include <caramel/prompts/terminal.hpp>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// SelectPrompt
// ---------------------------------------------------------------------------
class SelectPrompt {
public:
    // Options can be plain strings (label == value) or {label, value} pairs
    struct Option {
        std::string label;
        std::string value;
    };

    explicit SelectPrompt(std::string label,
                          std::vector<std::string> options,
                          TerminalOutput* out = nullptr,
                          TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {
        for (auto& o : options) {
            options_.push_back({o, o});
        }
    }

    SelectPrompt(std::string label,
                 std::vector<Option> options,
                 TerminalOutput* out = nullptr,
                 TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , options_(std::move(options))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {}

    SelectPrompt& default_value(std::string d) { default_ = std::move(d); return *this; }
    SelectPrompt& hint(std::string h)          { hint_    = std::move(h); return *this; }

    // Ask the user. Returns the value of the selected option.
    std::string ask() {
        if (options_.empty()) throw std::runtime_error("SelectPrompt: no options provided");

        while (true) {
            render_prompt();
            std::string raw = in_->read_line();

            // Try numeric selection (1-based)
            if (!raw.empty()) {
                bool is_num = true;
                for (char c : raw) if (!std::isdigit(c)) { is_num = false; break; }
                if (is_num) {
                    int idx = std::stoi(raw) - 1;
                    if (idx >= 0 && idx < static_cast<int>(options_.size())) {
                        return options_[idx].value;
                    }
                }
                // Try label match
                for (auto& opt : options_) {
                    if (opt.label == raw || opt.value == raw) return opt.value;
                }
            }

            // Empty → default
            if (raw.empty() && default_) return *default_;

            render_error("Invalid selection. Enter a number between 1 and " +
                         std::to_string(options_.size()) + ".");
        }
    }

    operator std::string() { return ask(); }

    const std::string& label() const { return label_; }
    const std::vector<Option>& options() const { return options_; }

private:
    void render_prompt() {
        std::string out;
        out += ansi::bold + ansi::green + " > " + ansi::reset;
        out += ansi::bold + label_ + ansi::reset + "\n";
        for (std::size_t i = 0; i < options_.size(); ++i) {
            out += "   ";
            out += ansi::cyan + std::to_string(i + 1) + ". " + ansi::reset;
            if (default_ == options_[i].value) {
                out += ansi::bold + options_[i].label + ansi::reset;
            } else {
                out += options_[i].label;
            }
            out += "\n";
        }
        out += ansi::gray + "   Enter number: " + ansi::reset;
        out_->write(out);
        out_->flush();
    }

    void render_error(const std::string& msg) {
        out_->write(ansi::red + std::string("   ! ") + msg + ansi::reset + "\n");
        out_->flush();
    }

    std::string            label_;
    std::vector<Option>    options_;
    std::optional<std::string> default_;
    std::optional<std::string> hint_;

    StdoutOutput default_out_;
    StdinInput   default_in_;
    TerminalOutput* out_;
    TerminalInput*  in_;
};

// ---------------------------------------------------------------------------
// Free functions
// ---------------------------------------------------------------------------
inline SelectPrompt select(std::string label,
                            std::vector<std::string> options,
                            TerminalOutput* out = nullptr,
                            TerminalInput*  in  = nullptr) {
    return SelectPrompt(std::move(label), std::move(options), out, in);
}

inline SelectPrompt select(std::string label,
                            std::vector<SelectPrompt::Option> options,
                            TerminalOutput* out = nullptr,
                            TerminalInput*  in  = nullptr) {
    return SelectPrompt(std::move(label), std::move(options), out, in);
}

} // namespace caramel::prompts
