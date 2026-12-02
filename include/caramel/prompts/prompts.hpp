#pragma once
// prompts.hpp — Caramel Prompts: beautiful CLI prompts
//
// Quick start:
//
//   #include <caramel/prompts/prompts.hpp>
//   using namespace caramel::prompts;
//
//   auto name = text("What is your name?").placeholder("John").required().ask();
//   auto lang = select("Pick a language:", {"C++", "Rust", "Go"}).ask();
//   auto ok   = confirm("Are you sure?").default_value(true).ask();
//
//   auto bar = progress("Processing", 100);
//   bar.start();
//   for (auto& item : items) {
//       process(item);
//       bar.advance();
//   }
//   bar.finish();

#include <caramel/prompts/terminal.hpp>
#include <caramel/prompts/fake.hpp>
#include <caramel/prompts/text.hpp>
#include <caramel/prompts/confirm.hpp>
#include <caramel/prompts/select.hpp>
#include <caramel/prompts/multiselect.hpp>
#include <caramel/prompts/search.hpp>
#include <caramel/prompts/table.hpp>
#include <caramel/prompts/spinner.hpp>
#include <caramel/prompts/progress.hpp>
#include <caramel/prompts/config.hpp>
#include <caramel/prompts/service_provider.hpp>
