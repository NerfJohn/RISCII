// Dummy

#define VERSION_NUMBER "v0.0.1"
#define VERSION_HASH   "devbuild"
#define VERSION_DATE   "2026-12-29"

#include "Device/MyExit.h"
#include "Device/MyLog.h"
#include "Device/MyOpts.h"

#include <vector>

using namespace std;

int main(int argc, char* argv[]) {

    /*
    LOGE("START");
    vector<CliResult> foo;
    foo.reserve(3);
    for (int i = 0; i < 3; i++) {
        LOGE("creating " + to_string(i));
        CliResult a = CliResult(CLIOPT_LONER, "Orig", to_string(i));
        CliResult b = CliResult(CLIOPT_FILE, "borig");
        b = move(a);
        //foo.push_back(a);
        LOGE("added " + to_string(i));
    }
    LOGE("END");
    LOGE(to_string(foo.size()));
    */

    LOGE(to_string(MyOpts_addLonerFlag("-h")));
    LOGE(to_string(MyOpts_addLonerFlag("--h")));
    LOGE(to_string(MyOpts_addOptionFlag("------ll", {"error", "warning"})));
    LOGE(to_string(MyOpts_addOptionFlag("-ll", {"error", "warning"})));

    MyExit_exit(EXITEVT_SUCCESS);
}
