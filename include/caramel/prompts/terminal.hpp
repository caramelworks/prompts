#pragma once
// terminal.hpp — ANSI helpers and terminal control utilities

#include <cstdio>
#include <iostream>
#include <string>
#include <string_view>
#include <unistd.h>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// ANSI escape code helpers
// ---------------------------------------------------------------------------
namespace ansi {

// Use inline std::string so concatenation with + works naturally.
inline const std::string reset      = "\033[0m";
inline const std::string bold       = "\033[1m";
inline const std::string dim        = "\033[2m";
inline const std::string italic     = "\033[3m";
inline const std::string underline  = "\033[4m";

// Foreground colours
inline const std::string black   = "\033[30m";
inline const std::string red     = "\033[31m";
inline const std::string green   = "\033[32m";
inline const std::string yellow  = "\033[33m";
inline const std::string blue    = "\033[34m";
inline const std::string magenta = "\033[35m";
inline const std::string cyan    = "\033[36m";
inline const std::string white   = "\033[37m";
inline const std::string gray    = "\033[90m";

// Background colours
inline const std::string bg_black   = "\033[40m";
inline const std::string bg_green   = "\033[42m";
inline const std::string bg_blue    = "\033[44m";
inline const std::string bg_cyan    = "\033[46m";

// Cursor
inline std::string move_up(int n)   { return "\033[" + std::to_string(n) + "A"; }
inline std::string move_down(int n) { return "\033[" + std::to_string(n) + "B"; }
inline std::string erase_line()     { return "\033[2K\r"; }
inline std::string hide_cursor()    { return "\033[?25l"; }
inline std::string show_cursor()    { return "\033[?25h"; }
inline std::string save_cursor()    { return "\033[s"; }
inline std::string restore_cursor() { return "\033[u"; }

} // namespace ansi

// ---------------------------------------------------------------------------
// Output stream abstraction — swappable in tests
// ---------------------------------------------------------------------------
struct TerminalOutput {
    virtual ~TerminalOutput() = default;
    virtual void write(std::string_view text) = 0;
    virtual void flush() = 0;
};

struct StdoutOutput : TerminalOutput {
    void write(std::string_view text) override {
        std::fwrite(text.data(), 1, text.size(), stdout);
    }
    void flush() override { std::fflush(stdout); }
};

// Input stream abstraction
struct TerminalInput {
    virtual ~TerminalInput() = default;
    virtual std::string read_line() = 0;
    virtual bool is_interactive() const = 0;
};

struct StdinInput : TerminalInput {
    std::string read_line() override {
        std::string line;
        std::getline(std::cin, line);
        return line;
    }
    bool is_interactive() const override {
        return ::isatty(STDIN_FILENO) != 0;
    }
};

} // namespace caramel::prompts
