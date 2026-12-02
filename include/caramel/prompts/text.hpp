#pragma once
// text.hpp — Text input prompt with placeholder, default, and validation

#include <caramel/prompts/terminal.hpp>
#include <functional>
#include <optional>
#include <string>
#include <memory>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// TextPrompt
// ---------------------------------------------------------------------------
class TextPrompt {
public:
    explicit TextPrompt(std::string label,
                        TerminalOutput* out = nullptr,
                        TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {}

    TextPrompt& placeholder(std::string p)       { placeholder_ = std::move(p); return *this; }
    TextPrompt& default_value(std::string d)     { default_    = std::move(d);  return *this; }
    TextPrompt& required(bool r = true)          { required_   = r;             return *this; }
    TextPrompt& hint(std::string h)              { hint_       = std::move(h);  return *this; }

    TextPrompt& validate(std::function<std::optional<std::string>(const std::string&)> fn) {
        validator_ = std::move(fn);
        return *this;
    }

    // Prompt the user and return their input.
    std::string ask() {
        while (true) {
            render_prompt();
            std::string raw = in_->read_line();

            // Apply default if empty
            std::string value = raw.empty() ? default_.value_or("") : raw;

            // Required check
            if (required_ && value.empty()) {
                render_error("This field is required.");
                continue;
            }

            // Custom validation
            if (validator_) {
                auto err = validator_(value);
                if (err) {
                    render_error(*err);
                    continue;
                }
            }

            return value;
        }
    }

    // Alias for ask()
    operator std::string() { return ask(); }

    // Accessors for test inspection
    const std::string& label()       const { return label_; }
    const std::optional<std::string>& get_placeholder() const { return placeholder_; }
    const std::optional<std::string>& get_default()     const { return default_; }
    bool is_required()               const { return required_; }

private:
    void render_prompt() {
        std::string out;
        out += ansi::bold;
        out += ansi::green;
        out += " > ";
        out += ansi::reset;
        out += ansi::bold;
        out += label_;
        out += ansi::reset;
        if (hint_) {
            out += ansi::gray;
            out += " (" + *hint_ + ")";
            out += ansi::reset;
        }
        out += "\n";
        out += ansi::cyan;
        out += "   ";
        if (placeholder_ && default_.value_or("").empty()) {
            out += ansi::dim + *placeholder_ + ansi::reset + "\n   ";
        }
        out += ansi::reset;
        out_->write(out);
        out_->flush();
    }

    void render_error(const std::string& msg) {
        std::string out;
        out += ansi::red;
        out += "   ! ";
        out += msg;
        out += ansi::reset;
        out += "\n";
        out_->write(out);
        out_->flush();
    }

    std::string               label_;
    std::optional<std::string> placeholder_;
    std::optional<std::string> default_;
    std::optional<std::string> hint_;
    bool                      required_{false};
    std::function<std::optional<std::string>(const std::string&)> validator_;

    StdoutOutput default_out_;
    StdinInput   default_in_;
    TerminalOutput* out_;
    TerminalInput*  in_;
};

// ---------------------------------------------------------------------------
// Free function: prompts::text("label")
// ---------------------------------------------------------------------------
inline TextPrompt text(std::string label,
                       TerminalOutput* out = nullptr,
                       TerminalInput*  in  = nullptr) {
    return TextPrompt(std::move(label), out, in);
}

} // namespace caramel::prompts
