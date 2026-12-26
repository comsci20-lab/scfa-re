// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cmath>
#include "online/Json.h"

namespace scfa::online
{
  // Only a completed observer run publishes a report. Lua's GameEnded is independent of stream completion.
  inline JsonNode ReplayReport(
    std::vector<JsonNode> samples,
    bool gameEnded,
    unsigned comparisons
  )
  {
    return JsonObject(
      {{"complete", JsonBool(true)},
       {"gameEnded", JsonBool(gameEnded)},
       {"comparisons", JsonNumber(comparisons)},
       {"samples", JsonArray(std::move(samples))}}
    );
  }

  inline bool ValidReplayReport(
    const JsonNode& report
  )
  {
    using Kind = JsonNode::Kind;
    const auto* ended = report.Get("gameEnded");
    const auto* samples = report.Get("samples");
    const double comparisons = report.Number("comparisons", -1);
    if (
      !report.Bool("complete") || !ended || ended->kind != Kind::Bool || comparisons < 0 ||
      !std::isfinite(comparisons) || std::floor(comparisons) != comparisons || !samples || samples->items.empty()
    )
      return false;

    double previous = -1;
    for (const auto& sample : samples->items) {
      const auto* armies = sample.Get("armies");
      const double tick = sample.Number("tick", -1);
      if (tick <= previous || !armies || armies->items.empty())
        return false;
      previous = tick;
      for (const auto& army : armies->items) {
        const auto* name = army.Get("name");
        const auto* score = army.Get("score");
        if (
          army.Number("index", -1) < 0 || !name || name->kind != Kind::String || !score || score->kind != Kind::Object
        )
          return false;
      }
    }
    return true;
  }
} // namespace scfa::online
