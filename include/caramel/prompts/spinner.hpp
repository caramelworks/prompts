#pragma once
// spinner.hpp — Loading spinner with a task callback

#include <caramel/prompts/terminal.hpp>
#include <chrono>
#include <functional>
#include <string>
#include <thread>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// Spinner — shows an animated spinner while executing a callable
// ---------------------------------------------------------------------------
class Spinner {
public:
    explicit Spinner(std::string label, TerminalOutput* out = nullptr)
        : label_(std::move(label))
        , out_(out ? out : &default_out_)
    {}

    Spinner& frames(std::vector<std::string> f)  { frames_ = std::move(f); return *this; }
    Spinner& interval(std::chrono::milliseconds i) { interval_ = i; return *this; }

    // Spin while executing fn. Returns fn's return value.
    template <typename Fn>
    auto spin(Fn&& fn) -> decltype(fn()) {
        using R = decltype(fn());

        bool done = false;
        std::exception_ptr ex;

        // Start spinner thread
        std::thread spinner_thread([this, &done, &ex]() {
            std::size_t frame = 0;
            out_->write(ansi::hide_cursor());
            while (!done) {
                std::string line;
                line += ansi::erase_line();
                line += ansi::cyan + frames_[frame % frames_.size()] + " " + ansi::reset;
                line += label_;
                out_->write(line);
                out_->flush();
                std::this_thread::sleep_for(interval_);
                ++frame;
            }
        });

        R result{};
        try {
            result = fn();
        } catch (...) {
            ex = std::current_exception();
        }
        done = true;
        spinner_thread.join();

        // Clear line and show done
        std::string line;
        line += ansi::erase_line();
        line += ansi::green + std::string("+ ") + ansi::reset;
        line += label_ + "\n";
        line += ansi::show_cursor();
        out_->write(line);
        out_->flush();

        if (ex) std::rethrow_exception(ex);
        return result;
    }

    // Void specialization
    void spin_void(std::function<void()> fn) {
        spin<std::function<int()>>([&fn]() { fn(); return 0; });
    }

    const std::string& label() const { return label_; }

private:
    std::string label_;
    std::vector<std::string> frames_{"⠋","⠙","⠹","⠸","⠼","⠴","⠦","⠧","⠇","⠏"};
    std::chrono::milliseconds interval_{100};

    StdoutOutput default_out_;
    TerminalOutput* out_;
};

// ---------------------------------------------------------------------------
// Free function: spin("label", fn) → returns fn()
// ---------------------------------------------------------------------------
template <typename Fn>
auto spin(std::string label, Fn&& fn, TerminalOutput* out = nullptr)
    -> decltype(fn()) {
    Spinner s(std::move(label), out);
    return s.spin(std::forward<Fn>(fn));
}

} // namespace caramel::prompts
