# caramel/prompts

Beautiful CLI prompts for Caramel applications — C++ port of [Laravel Prompts](https://laravel.com/docs/prompts).

## Install

```bash
caramel install prompts
```

## Quick Start

```cpp
#include <caramel/prompts/prompts.hpp>
using namespace caramel::prompts;

// Text input
auto name = text("What is your name?")
    .placeholder("Jane Doe")
    .required()
    .ask();

// Single select
auto lang = select("Choose a language:", {"C++", "Rust", "Go"}).ask();

// Multi-select
auto features = multiselect("Pick features:", {"Auth", "Cache", "Queue"}).ask();

// Confirmation
bool ok = confirm("Deploy to production?").default_value(false).ask();

// Search
auto item = search("Find a package:", [](const std::string& q) {
    std::vector<std::string> all = {"sanctum", "scout", "horizon", "reverb"};
    std::vector<std::string> res;
    for (auto& s : all)
        if (s.find(q) != std::string::npos) res.push_back(s);
    return res;
}).ask();

// Table
table({"Name", "Version", "Status"})
    .rows({
        {"sanctum", "0.1.0", "installed"},
        {"scout",   "0.1.0", "installed"},
    })
    .render();

// Spinner
auto result = spin("Connecting to database...", [] {
    // ... do work ...
    return 42;
});

// Progress bar
auto bar = progress("Migrating records", 1000);
bar.start();
for (std::size_t i = 0; i < 1000; ++i) {
    // ... process record i ...
    bar.advance();
}
bar.finish();
```

## Testing with Fake IO

All prompts accept optional `TerminalOutput*` and `TerminalInput*` for testing:

```cpp
#include <caramel/prompts/fake.hpp>

FakeOutput out;
FakeInput  in({"Alice"});   // pre-programmed responses

auto name = text("Name?", &out, &in).required().ask();
assert(name == "Alice");
assert(out.contains("Name?"));
```

## Prompts Reference

| Prompt | Free Function | Returns |
|--------|--------------|---------|
| Text input | `text("label")` | `std::string` |
| Yes/no | `confirm("label")` | `bool` |
| Single select | `select("label", options)` | `std::string` |
| Multi-select | `multiselect("label", options)` | `std::vector<std::string>` |
| Search | `search("label", fn)` | `std::string` |
| Table | `table(headers, rows)` | renders to stdout |
| Spinner | `spin("label", fn)` | `fn()` return value |
| Progress | `progress("label", total)` | `ProgressBar` |
