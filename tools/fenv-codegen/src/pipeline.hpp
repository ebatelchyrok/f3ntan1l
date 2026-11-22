#pragma once
#ifndef FENTANYL_CODEGEN_PIPELINE_HPP
#define FENTANYL_CODEGEN_PIPELINE_HPP

// IR -> normalize pipeline plus the helpers every emit command shares.
//
// The using-declarations mirror the historical main.cpp prelude: the IR and
// manifest types stay unqualified in the domain TUs exactly as they were in the
// single-TU tool.

#include <cstdio>
#include <string>

#include "cli.hpp"
#include "diag.hpp"
#include "fentanyl/codegen/ir.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/normalize.hpp"

using fentanyl::codegen::DumpIR;
using fentanyl::codegen::Json;
using fentanyl::codegen::LoadOptions;
using fentanyl::codegen::NormalizeReport;

struct PipelineResult {
  DumpIR normalized;
  NormalizeReport report;
};

LoadOptions MakeLoadOptions(const Cli &cli);

PipelineResult RunPipeline(const Cli &cli, fentanyl::codegen::DiagSink &diag);

std::string SourceOf(const DumpIR &ir, const std::string &category);

void PrintSummary(const DumpIR &ir, std::FILE *stream);

void PrintReportWarnings(const NormalizeReport &report);

bool RenderManifestOrReport(const DumpIR &ir, const NormalizeReport &report,
                            std::string &text);

std::string AsciiLower(std::string text);

// Generated headers must never land in the shipped SDK tree.
bool IsUnderSdkInclude(const fs::path &repo_root, const fs::path &out_dir);

#endif // FENTANYL_CODEGEN_PIPELINE_HPP
