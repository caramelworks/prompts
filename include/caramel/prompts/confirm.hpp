#pragma once
// confirm.hpp — Yes/no confirmation prompt

#include <caramel/prompts/terminal.hpp>
#include <optional>
#include <string>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// ConfirmPrompt
// ---------------------------------------------------------------------------
class ConfirmPrompt {
public:
    explicit ConfirmPrompt(std::string label,
                           TerminalOutput* out = nullptr,
                           TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {}

    ConfirmPrompt& default_value(bool d) { default_ = d; return *this; }
    ConfirmPrompt& yes_label(std::string y) { yes_label_ = std::move(y); return *this; }
    ConfirmPrompt& no_label(std::string n)  { no_label_  = std::move(n); return *this; }

    // Ask the user. Returns true for yes, false for no.
    bool ask() {
        while (true) {
            render_prompt();
            std::string raw = in_->read_line();

            if (raw.empty() && default_.has_value()) {
                return *default_;
            }

            // Accept y/yes/n/no (case-insensitive)
            if (raw == "y" || raw == "Y" || raw == "yes" || raw == "YES" || raw == "Yes") return true;
            if (raw == "n" || raw == "N" || raw == "no"  || raw == "NO"  || raw == "No")  return false;

            render_error("Please enter 'y' or 'n'.");
        }
    }

    operator bool() { return ask(); }

    const std::string& label() const { return label_; }

private:
    void render_prompt() {
        std::string out;
        out += ansi::bold + ansi::green + " > " + ansi::reset;
        out += ansi::bold + label_ + ansi::reset;
        out += ansi::gray;
        out += " [";
        if (default_ == true)       out += "Y/n";
        else if (default_ == false) out += "y/N";
        else                        out += "y/n";
        out += "] ";
        out += ansi::reset;
        out_->write(out);
        out_->flush();
    }

    void render_error(const std::string& msg) {
        out_->write(ansi::red + std::string("   ! ") + msg + ansi::reset + "\n");
        out_->flush();
    }

    std::string            label_;
    std::optional<bool>    default_;
    std::string            yes_label_{"Yes"};
    std::string            no_label_{"No"};

    StdoutOutput default_out_;
    StdinInput   default_in_;
    TerminalOutput* out_;
    TerminalInput*  in_;
};

// ---------------------------------------------------------------------------
// Free function
// ---------------------------------------------------------------------------
inline ConfirmPrompt confirm(std::string label,
                              TerminalOutput* out = nullptr,
                              TerminalInput*  in  = nullptr) {
    return ConfirmPrompt(std::move(label), out, in);
}

} // namespace caramel::prompts
