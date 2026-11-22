// fenv-codegen: self-test driver.
//
// The groups run in the historical block order, so splitting the old single
// RunSelfTest into per-domain TUs left the PASS/FAIL stream, the skip decisions
// and the final check count byte-identical. The golden fixture run is produced
// once here and handed to the groups that assert against it.

#include <cstdio>

#include "cli.hpp"
#include "selftest.hpp"

int RunSelfTest(const Cli &cli) {
  TestState test;
  const GoldenFixture golden = LoadGoldenFixture(cli);

  SelfTestCore(test, golden);
  SelfTestSchema(test, cli, golden);
  SelfTestEvents(test, cli, golden);
  SelfTestDomain(test, golden);
  SelfTestGameDatabase(test, cli);
  SelfTestAbilitySpecials(test, cli);
  SelfTestMap(test, cli);
  SelfTestIr(test, golden);
  SelfTestEngineInterfaces(test, cli);
  SelfTestNetprops(test, cli);
  SelfTestWireIds(test, cli);
  SelfTestHud(test);
  // BEGIN feat/cg-batch2 groups (resources | script-ids | netmsgs).
  SelfTestResources(test);
  SelfTestScriptIds(test, cli);
  SelfTestNetMsgs(test, cli);
  // END feat/cg-batch2 groups.
  SelfTestGlobals(test, golden, cli);
  SelfTestPlayersTeams(test, cli);
  SelfTestEntitiesRoles(test, cli);
  SelfTestScriptSurface(test, cli);
  SelfTestBlobSurface(test, cli);
  SelfTestSchemaEnums(test, cli, golden);
  SelfTestProtobuf(test, cli);

  std::fprintf(stdout, "[%s] self-test: %d checks, %d failed\n", kTool,
               test.checks, test.failures);
  return test.failures == 0 ? kExitOk : kExitFailure;
}
