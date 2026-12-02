#pragma once
// multiselect.hpp — Multi-select prompt with checkboxes

#include <caramel/prompts/terminal.hpp>
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// MultiselectPrompt
// ---------------------------------------------------------------------------
class MultiselectPrompt {
public:
    struct Option {
        std::string label;
        std::string value;
        bool        checked{false};
    };

    explicit MultiselectPrompt(std::string label,
                               std::vector<std::string> options,
                               TerminalOutput* out = nullptr,
                               TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {
        for (auto& o : options) options_.push_back({o, o, false});
    }

    MultiselectPrompt(std::string label,
                      std::vector<Option> options,
                      TerminalOutput* out = nullptr,
                      TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , options_(std::move(options))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {}

    MultiselectPrompt& required(bool r = true)  { required_ = r;  return *this; }
    MultiselectPrompt& hint(std::string h)       { hint_ = std::move(h); return *this; }

    // Pre-select options by value
    MultiselectPrompt& default_values(std::vector<std::string> defaults) {
        for (auto& d : defaults) {
            for (auto& opt : options_) {
                if (opt.value == d) opt.checked = true;
            }
        }
        return *this;
    }

    // Returns the values of all selected options.
    std::vector<std::string> ask() {
        if (options_.empty()) throw std::runtime_error("MultiselectPrompt: no options");

        while (true) {
            render_prompt();
            std::string raw = in_->read_line();

            if (raw.empty()) {
                // Confirm current selection
                std::vector<std::string> selected;
                for (auto& opt : options_) {
                    if (opt.checked) selected.push_back(opt.value);
                }
                if (required_ && selected.empty()) {
                    render_error("Select at least one option.");
                    continue;
                }
                return selected;
            }

            // Parse comma-separated numbers: "1,3" or individual toggles
            // Split by comma
            std::vector<int> indices;
            std::string token;
            for (char c : raw + ",") {
                if (c == ',') {
                    if (!token.empty()) {
                        bool ok = true;
                        for (char t : token) if (!std::isdigit(t)) { ok = false; break; }
                        if (ok) indices.push_back(std::stoi(token) - 1);
                        token.clear();
                    }
                } else {
                    token += c;
                }
            }

            bool any_valid = false;
            for (int idx : indices) {
                if (idx >= 0 && idx < static_cast<int>(options_.size())) {
                    options_[idx].checked = !options_[idx].checked;
                    any_valid = true;
                }
            }
            if (!any_valid) {
                render_error("Invalid selection.");
            }
        }
    }

    const std::string& label() const { return label_; }
    const std::vector<Option>& options() const { return options_; }

private:
    void render_prompt() {
        std::string out;
        out += ansi::bold + ansi::green + " > " + ansi::reset;
        out += ansi::bold + label_ + ansi::reset + "\n";
        out += ansi::gray + "   (space=toggle, enter=confirm, comma-sep numbers)\n" + ansi::reset;
        for (std::size_t i = 0; i < options_.size(); ++i) {
            out += "   ";
            if (options_[i].checked) {
                out += ansi::green + "[x] " + ansi::reset;
            } else {
                out += ansi::gray  + "[ ] " + ansi::reset;
            }
            out += ansi::cyan + std::to_string(i + 1) + ". " + ansi::reset;
            out += options_[i].label + "\n";
        }
        out += ansi::gray + "   Toggle numbers (e.g. 1,3) or Enter to confirm: " + ansi::reset;
        out_->write(out);
        out_->flush();
    }

    void render_error(const std::string& msg) {
        out_->write(ansi::red + std::string("   ! ") + msg + ansi::reset + "\n");
        out_->flush();
    }

    std::string         label_;
    std::vector<Option> options_;
    bool                required_{false};
    std::optional<std::string> hint_;

    StdoutOutput default_out_;
    StdinInput   default_in_;
    TerminalOutput* out_;
    TerminalInput*  in_;
};

// ---------------------------------------------------------------------------
// Free function
// ---------------------------------------------------------------------------
inline MultiselectPrompt multiselect(std::string label,
                                     std::vector<std::string> options,
                                     TerminalOutput* out = nullptr,
                                     TerminalInput*  in  = nullptr) {
    return MultiselectPrompt(std::move(label), std::move(options), out, in);
}

} // namespace caramel::prompts
