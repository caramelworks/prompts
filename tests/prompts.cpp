#include <caramel/prompts/prompts.hpp>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace caramel::prompts;

static int passed = 0;
static int failed = 0;

static void require(bool cond, const char* msg) {
    if (cond) { ++passed; std::cout << "  PASS: " << msg << "\n"; }
    else       { ++failed; std::cerr << "  FAIL: " << msg << "\n"; }
}

// ---------------------------------------------------------------------------
// 1. TextPrompt
// ---------------------------------------------------------------------------
static void test_text_prompt() {
    std::cout << "--- text prompt ---\n";

    FakeOutput out;
    FakeInput  in({"Alice"});
    auto result = text("Your name", &out, &in).ask();
    require(result == "Alice", "text: basic input returns value");
    require(out.contains("Your name"), "text: label is rendered");

    // Default value
    FakeOutput out2;
    FakeInput  in2({""});
    auto result2 = text("Name", &out2, &in2).default_value("Bob").ask();
    require(result2 == "Bob", "text: empty input returns default");

    // Required — first empty, then valid
    FakeOutput out3;
    FakeInput  in3({"", "Carol"});
    auto result3 = text("Name", &out3, &in3).required().ask();
    require(result3 == "Carol", "text: required retries on empty");
    require(out3.contains("required"), "text: required error shown");

    // Custom validator
    FakeOutput out4;
    FakeInput  in4({"ab", "hello"});
    auto result4 = text("Name", &out4, &in4)
        .validate([](const std::string& v) -> std::optional<std::string> {
            if (v.size() < 3) return "Too short";
            return std::nullopt;
        })
        .ask();
    require(result4 == "hello", "text: validator retries on failure");
    require(out4.contains("Too short"), "text: validator error shown");
}

// ---------------------------------------------------------------------------
// 2. ConfirmPrompt
// ---------------------------------------------------------------------------
static void test_confirm_prompt() {
    std::cout << "--- confirm prompt ---\n";

    FakeOutput out;
    FakeInput  in({"y"});
    bool yes = confirm("Delete?", &out, &in).ask();
    require(yes == true, "confirm: 'y' returns true");
    require(out.contains("Delete?"), "confirm: label rendered");

    FakeOutput out2;
    FakeInput  in2({"n"});
    bool no = confirm("Proceed?", &out2, &in2).ask();
    require(no == false, "confirm: 'n' returns false");

    // Default value
    FakeOutput out3;
    FakeInput  in3({""});
    bool def = confirm("Sure?", &out3, &in3).default_value(true).ask();
    require(def == true, "confirm: empty input returns default true");

    FakeOutput out4;
    FakeInput  in4({""});
    bool def2 = confirm("Sure?", &out4, &in4).default_value(false).ask();
    require(def2 == false, "confirm: empty input returns default false");

    // Invalid then valid
    FakeOutput out5;
    FakeInput  in5({"maybe", "yes"});
    bool val = confirm("OK?", &out5, &in5).ask();
    require(val == true, "confirm: invalid input retried");

    // Full word forms
    FakeOutput out6;
    FakeInput  in6({"Yes"});
    bool yes2 = confirm("?", &out6, &in6).ask();
    require(yes2 == true, "confirm: 'Yes' accepted");

    FakeOutput out7;
    FakeInput  in7({"No"});
    bool no2 = confirm("?", &out7, &in7).ask();
    require(no2 == false, "confirm: 'No' accepted");
}

// ---------------------------------------------------------------------------
// 3. SelectPrompt
// ---------------------------------------------------------------------------
static void test_select_prompt() {
    std::cout << "--- select prompt ---\n";

    FakeOutput out;
    FakeInput  in({"2"});
    auto result = select("Pick one", {"Apple", "Banana", "Cherry"}, &out, &in).ask();
    require(result == "Banana", "select: numeric selection returns correct value");
    require(out.contains("Pick one"), "select: label rendered");
    require(out.contains("1."), "select: options numbered from 1");

    // Label match
    FakeOutput out2;
    FakeInput  in2({"Cherry"});
    auto result2 = select("Fruit", {"Apple", "Banana", "Cherry"}, &out2, &in2).ask();
    require(result2 == "Cherry", "select: label match works");

    // Default
    FakeOutput out3;
    FakeInput  in3({""});
    auto result3 = select("Color", {"Red", "Green", "Blue"}, &out3, &in3)
                    .default_value("Green")
                    .ask();
    require(result3 == "Green", "select: empty returns default");

    // Invalid then valid
    FakeOutput out4;
    FakeInput  in4({"99", "1"});
    auto result4 = select("X", std::vector<std::string>{"A", "B"}, &out4, &in4).ask();
    require(result4 == "A", "select: out-of-range retried");
    require(out4.contains("Invalid"), "select: error shown for bad input");

    // Option with separate value
    FakeOutput out5;
    FakeInput  in5({"1"});
    std::vector<SelectPrompt::Option> opts = {{"Alpha", "a"}, {"Beta", "b"}};
    auto result5 = select("Letter", opts, &out5, &in5).ask();
    require(result5 == "a", "select: option value differs from label");
}

// ---------------------------------------------------------------------------
// 4. MultiselectPrompt
// ---------------------------------------------------------------------------
static void test_multiselect_prompt() {
    std::cout << "--- multiselect prompt ---\n";

    // Toggle 1 and 3, then confirm
    FakeOutput out;
    FakeInput  in({"1,3", ""});
    auto selected = multiselect("Pick features", {"A", "B", "C"}, &out, &in).ask();
    require(selected.size() == 2, "multiselect: 2 items selected");
    require(std::find(selected.begin(), selected.end(), "A") != selected.end(), "multiselect: A selected");
    require(std::find(selected.begin(), selected.end(), "C") != selected.end(), "multiselect: C selected");
    require(out.contains("Pick features"), "multiselect: label rendered");

    // All deselected confirm
    FakeOutput out2;
    FakeInput  in2({""});
    auto empty_sel = multiselect("Items", {"X", "Y"}, &out2, &in2).ask();
    require(empty_sel.empty(), "multiselect: empty selection allowed by default");

    // Required — must select at least one
    FakeOutput out3;
    FakeInput  in3({"", "1", ""});
    auto req_sel = multiselect("Required", {"P", "Q"}, &out3, &in3).required().ask();
    require(!req_sel.empty(), "multiselect: required retries on empty");

    // Pre-checked defaults
    FakeOutput out4;
    FakeInput  in4({""});
    auto pre = multiselect("Tags", {"foo", "bar", "baz"}, &out4, &in4)
                .default_values({"foo", "baz"})
                .ask();
    require(pre.size() == 2, "multiselect: defaults pre-checked");
}

// ---------------------------------------------------------------------------
// 5. SearchPrompt
// ---------------------------------------------------------------------------
static void test_search_prompt() {
    std::cout << "--- search prompt ---\n";

    // Static fruits list
    std::vector<std::string> fruits = {"apple", "apricot", "banana", "blueberry", "cherry"};
    auto search_fn = [&fruits](const std::string& q) {
        std::vector<std::string> res;
        for (auto& f : fruits) {
            if (f.find(q) != std::string::npos) res.push_back(f);
        }
        return res;
    };

    // Query "ap" → ["apple", "apricot"], select 1
    FakeOutput out;
    FakeInput  in({"ap", "1"});
    auto result = search("Search fruit", search_fn, &out, &in).ask();
    require(result == "apple", "search: first result selected by number");

    // No match, then match
    FakeOutput out2;
    FakeInput  in2({"xyz", "ban", "1"});
    auto result2 = search("Search fruit", search_fn, &out2, &in2).ask();
    require(result2 == "banana", "search: re-search on no results");

    // Label rendered
    require(out.contains("Search fruit"), "search: label rendered");
}

// ---------------------------------------------------------------------------
// 6. Table
// ---------------------------------------------------------------------------
static void test_table() {
    std::cout << "--- table ---\n";

    FakeOutput out;
    Table t({"Name", "Age", "City"}, &out);
    t.rows({{"Alice", "30", "Paris"}, {"Bob", "25", "Berlin"}});
    t.render();

    require(out.contains("Name"), "table: header Name present");
    require(out.contains("Age"), "table: header Age present");
    require(out.contains("Alice"), "table: row data Alice present");
    require(out.contains("Bob"), "table: row data Bob present");
    require(out.contains("Paris"), "table: row data Paris present");
    require(out.contains("|"), "table: borders present");

    // Empty table
    FakeOutput out2;
    Table t2({"X", "Y"}, &out2);
    t2.render();
    require(out2.contains("X"), "table: single-header table renders");

    // to_string
    FakeOutput out3;
    Table t3({"Col"}, &out3);
    t3.row({"value"});
    t3.render();
    require(out3.contains("Col"),   "table: to string contains header");
    require(out3.contains("value"), "table: to string contains row");

    // Accessors
    Table t4({"H1", "H2"}, nullptr);
    t4.rows({{"r1c1", "r1c2"}});
    require(t4.get_headers().size() == 2, "table: get_headers returns 2");
    require(t4.get_rows().size()   == 1, "table: get_rows returns 1");
}

// ---------------------------------------------------------------------------
// 7. Spinner
// ---------------------------------------------------------------------------
static void test_spinner() {
    std::cout << "--- spinner ---\n";

    FakeOutput out;
    // Spin with a quick task
    Spinner s("Loading", &out);
    int result = s.spin([]() -> int { return 42; });
    require(result == 42, "spinner: returns task result");
    require(out.contains("Loading"), "spinner: label written");

    // spin free function
    FakeOutput out2;
    auto val = spin("Computing", []() -> std::string { return "done"; }, &out2);
    require(val == "done", "spinner: free function returns result");

    // Exception propagation
    FakeOutput out3;
    bool threw = false;
    try {
        Spinner s3("Fail", &out3);
        s3.spin<std::function<int()>>([]() -> int { throw std::runtime_error("boom"); return 0; });
    } catch (const std::runtime_error& e) {
        threw = (std::string(e.what()) == "boom");
    }
    require(threw, "spinner: propagates exception from task");

    // Config accessors
    Spinner s2("Task", nullptr);
    require(s2.label() == "Task", "spinner: label accessor");
}

// ---------------------------------------------------------------------------
// 8. ProgressBar
// ---------------------------------------------------------------------------
static void test_progress() {
    std::cout << "--- progress ---\n";

    FakeOutput out;
    ProgressBar bar("Uploading", 10, &out);
    bar.start();
    require(bar.current() == 0, "progress: starts at 0");
    require(bar.total()   == 10, "progress: total correct");
    require(bar.percent() == 0.0, "progress: 0% initially");

    bar.advance(5);
    require(bar.current() == 5, "progress: advance by 5");
    require(bar.percent() == 50.0, "progress: 50% after 5");

    bar.advance(5);
    require(bar.current() == 10, "progress: advance to total");
    bar.finish();
    require(out.contains("Uploading"), "progress: label in output");
    require(out.contains("-- done"), "progress: done message");

    // Over-advance clamps
    FakeOutput out2;
    ProgressBar bar2("Test", 5, &out2);
    bar2.advance(100);
    require(bar2.current() == 5, "progress: advance clamps to total");

    // Set absolute
    FakeOutput out3;
    ProgressBar bar3("Set", 20, &out3);
    bar3.set(15);
    require(bar3.current() == 15, "progress: set to absolute value");

    // 0 total
    FakeOutput out4;
    ProgressBar bar4("Zero", 0, &out4);
    require(bar4.percent() == 100.0, "progress: 0 total → 100%");

    // each()
    FakeOutput out5;
    ProgressBar bar5("Items", 5, &out5);
    int sum = 0;
    bar5.each(5, [&sum](std::size_t i) { sum += static_cast<int>(i); });
    require(sum == 10, "progress: each calls fn for each item");
    require(bar5.current() == 5, "progress: each completes to total");
}

// ---------------------------------------------------------------------------
// 9. Config and ServiceProvider
// ---------------------------------------------------------------------------
static void test_config_and_provider() {
    std::cout << "--- config and service provider ---\n";

    auto& cfg = global_config();
    cfg.colors = false;
    require(!cfg.colors, "config: colors can be disabled");

    cfg.colors = true;
    require(cfg.colors, "config: colors can be re-enabled");

    cfg.table_style = "unicode";
    require(cfg.table_style == "unicode", "config: table_style settable");

    PromptsServiceProvider p;
    p.register_services();
    require(global_config().colors, "service_provider: register_services sets defaults");
    p.boot(); // should not throw
    require(true, "service_provider: boot does not throw");
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main() {
    std::cout << "=== Caramel Prompts Tests ===\n\n";

    test_text_prompt();
    test_confirm_prompt();
    test_select_prompt();
    test_multiselect_prompt();
    test_search_prompt();
    test_table();
    test_spinner();
    test_progress();
    test_config_and_provider();

    std::cout << "\nResults: " << passed << " passed, " << failed << " failed\n";
    return failed > 0 ? 1 : 0;
}
