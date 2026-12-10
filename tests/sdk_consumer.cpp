// Consumer-TU gate (SAM-102): umbrella headers must compile standalone,
// exactly as a third-party TU includes them. No test logic here: a build
// break means the SDK surface stopped being self-contained. dota.hpp pulls
// script.hpp which already includes omni.hpp, so both entries are covered.
#include <dota/dota.hpp>
#include <dota/omni.hpp>

int main() { return 0; }
