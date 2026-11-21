#pragma once
#ifndef FENTANYL_CODEGEN_DOMAIN_RENDER_HPP
#define FENTANYL_CODEGEN_DOMAIN_RENDER_HPP

// Private renderer entry points. BuildDomainTables/RenderDomain live in
// domain_tables.cpp; each artifact keeps its renderer and its committed-header
// parity check next to the rules it encodes.

#include <string>
#include <vector>

#include "fentanyl/codegen/emit_domain.hpp"

namespace fentanyl::codegen {

bool RenderDomainIds(const DomainTables &tables, std::string &out,
                     std::string &error);
bool RenderRecipes(const DomainTables &tables, std::string &out,
                   std::string &error);
bool RenderTalents(const DomainTables &tables, std::string &out,
                   std::string &error);
bool RenderFacets(const DomainTables &tables, std::string &out,
                  std::string &error);
bool RenderItems(const DomainTables &tables, std::string &out,
                 std::string &error);
bool RenderAbilities(const DomainTables &tables, std::string &out,
                     std::string &error);
bool RenderBuffs(const DomainTables &tables, std::string &out,
                 std::string &error);
bool RenderHeroUmbrella(const DomainTables &tables, std::string &out,
                        std::string &error);
bool RenderHeroShards(const DomainTables &tables,
                      std::vector<DomainArtifactFile> &files,
                      std::string &error);
bool RenderUnitsBuildings(const DomainTables &tables, std::string &out,
                          std::string &error);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_DOMAIN_RENDER_HPP
