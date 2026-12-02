#pragma once
// search.hpp — Searchable select prompt

#include <caramel/prompts/terminal.hpp>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// SearchPrompt — user types query, results filtered by callback
// ---------------------------------------------------------------------------
class SearchPrompt {
public:
    using SearchFn = std::function<std::vector<std::string>(const std::string&)>;

    explicit SearchPrompt(std::string label,
                          SearchFn    search_fn,
                          TerminalOutput* out = nullptr,
                          TerminalInput*  in  = nullptr)
        : label_(std::move(label))
        , search_fn_(std::move(search_fn))
        , out_(out ? out : &default_out_)
        , in_(in  ? in  : &default_in_)
    {}

    SearchPrompt& placeholder(std::string p) { placeholder_ = std::move(p); return *this; }
    SearchPrompt& hint(std::string h)        { hint_ = std::move(h); return *this; }

    // Returns the value selected.
    std::string ask() {
        // Phase 1: collect search query
        render_search_prompt();
        std::string query = in_->read_line();

        // Phase 2: show results and select
        while (true) {
            auto results = search_fn_(query);

            if (results.empty()) {
                out_->write(ansi::yellow + std::string("   No results for '") + query +
                            "'. Try again:\n" + ansi::reset);
                out_->flush();
                render_search_prompt();
                query = in_->read_line();
                continue;
            }

            render_results(results);
            std::string raw = in_->read_line();

            if (!raw.empty()) {
                bool is_num = true;
                for (char c : raw) if (!std::isdigit(c)) { is_num = false; break; }
                if (is_num) {
                    int idx = std::stoi(raw) - 1;
                    if (idx >= 0 && idx < static_cast<int>(results.size())) {
                        return results[idx];
                    }
                }
                // Maybe they typed a new search query
                query = raw;
                continue;
            }
            // Empty → new query
            render_search_prompt();
            query = in_->read_line();
        }
    }

    operator std::string() { return ask(); }

    const std::string& label() const { return label_; }

private:
    void render_search_prompt() {
        std::string out;
        out += ansi::bold + ansi::green + " > " + ansi::reset;
        out += ansi::bold + label_ + ansi::reset + "\n";
        out += ansi::gray + "   Search: " + ansi::reset;
        if (placeholder_) out += ansi::dim + *placeholder_ + ansi::reset + "\r" + ansi::gray + "   Search: " + ansi::reset;
        out_->write(out);
        out_->flush();
    }

    void render_results(const std::vector<std::string>& results) {
        std::string out;
        out += "\n";
        for (std::size_t i = 0; i < results.size(); ++i) {
            out += "   " + ansi::cyan + std::to_string(i + 1) + ". " + ansi::reset + results[i] + "\n";
        }
        out += ansi::gray + "   Enter number to select, or type new search: " + ansi::reset;
        out_->write(out);
        out_->flush();
    }

    std::string label_;
    SearchFn    search_fn_;
    std::optional<std::string> placeholder_;
    std::optional<std::string> hint_;

    StdoutOutput default_out_;
    StdinInput   default_in_;
    TerminalOutput* out_;
    TerminalInput*  in_;
};

// ---------------------------------------------------------------------------
// Free function
// ---------------------------------------------------------------------------
inline SearchPrompt search(std::string label,
                            SearchPrompt::SearchFn fn,
                            TerminalOutput* out = nullptr,
                            TerminalInput*  in  = nullptr) {
    return SearchPrompt(std::move(label), std::move(fn), out, in);
}

} // namespace caramel::prompts
