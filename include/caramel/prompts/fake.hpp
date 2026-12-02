#pragma once
// fake.hpp — Test doubles for prompts (programmatic input/output)

#include <caramel/prompts/terminal.hpp>
#include <deque>
#include <sstream>
#include <stdexcept>
#include <string>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// FakeOutput — captures all written text for assertions
// ---------------------------------------------------------------------------
struct FakeOutput : TerminalOutput {
    std::string buffer;

    void write(std::string_view text) override {
        buffer += text;
    }
    void flush() override {}

    void clear() { buffer.clear(); }
    bool contains(std::string_view substr) const {
        return buffer.find(substr) != std::string::npos;
    }
};

// ---------------------------------------------------------------------------
// FakeInput — feeds pre-programmed responses
// ---------------------------------------------------------------------------
struct FakeInput : TerminalInput {
    std::deque<std::string> responses;

    explicit FakeInput(std::initializer_list<std::string> resps)
        : responses(resps) {}

    explicit FakeInput(std::deque<std::string> resps)
        : responses(std::move(resps)) {}

    void push(std::string s) { responses.push_back(std::move(s)); }

    std::string read_line() override {
        if (responses.empty()) {
            throw std::runtime_error("FakeInput: no more responses queued");
        }
        std::string r = responses.front();
        responses.pop_front();
        return r;
    }

    bool is_interactive() const override { return false; }
};

} // namespace caramel::prompts
