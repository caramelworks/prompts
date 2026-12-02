#pragma once
// service_provider.hpp — Auto-registered service provider for caramel/prompts

#include <caramel/prompts/config.hpp>

namespace caramel::prompts {

// ---------------------------------------------------------------------------
// PromptsServiceProvider
//
// Registered automatically when the package is installed via:
//   caramel install prompts
//
// Provides: prompts configuration binding in the app container.
// ---------------------------------------------------------------------------
class PromptsServiceProvider {
public:
    // Called by the application container at boot.
    // In a real Caramel app this would receive Application& app.
    void register_services() {
        // Apply sensible defaults; user config overrides in config/prompts.hpp
        auto& cfg = global_config();
        cfg.colors = true;
        cfg.unicode_spinner = true;
        cfg.table_style = "ascii";
    }

    void boot() {
        // Nothing to boot — prompts are stateless
    }
};

} // namespace caramel::prompts
