#pragma once
// config.hpp — Default configuration for caramel/prompts

#include <string>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// PromptsConfig — runtime configuration (can be overridden by user)
// ---------------------------------------------------------------------------
struct PromptsConfig {
    // Colour output enabled (disable for CI/non-TTY)
    bool colors{true};

    // Default spinner frames
    // Use ASCII fallback for non-unicode terminals
    bool unicode_spinner{true};

    // Default table border style: "ascii" | "unicode"
    std::string table_style{"ascii"};

    // Global IO overrides for testing
    bool test_mode{false};
};

inline PromptsConfig& global_config() {
    static PromptsConfig cfg;
    return cfg;
}

} // namespace caramel::prompts
