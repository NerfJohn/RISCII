//==============================================================================
// main.cpp
//==============================================================================

#include "Common/include/MyExit.h"
#include "Common/include/MyLog.h"
#include "Cli/include/MyOpts.h"

using namespace std;

int main(int argc, char* argv[]) {

    LOGE(to_string(MyOpts_addLonerFlag("-h")));
    LOGE(to_string(MyOpts_addLonerFlag("--h")));
    LOGE(to_string(MyOpts_addOptionFlag("------ll", {"error", "warning"})));
    LOGE(to_string(MyOpts_addOptionFlag("-ll", {"error", "BAD BAD"})));
    LOGE(to_string(MyOpts_addOptionFlag("o", {"foo", "and bar"})));

    MyExit_exit(EXITEVT_SUCCESS);
}
