// Dummy

#include "version.h"

#include "Device/MyExit.h"
#include "Device/MyLog.h"

int main(int argc, char* argv[]) {
    LogLvl_e log = LOGLVL_WARNING;
    if (argc > 1) {
        log = (LogLvl_e)(atoi((argv[1])));
    }
        MyLog_setLevel(log);

    LOGE(std::string("VER ") + VERSION_NUMBER + "\n");
    LOGE(std::string("VER ") + VERSION_HASH + "\n");
    LOGE(std::string("VER ") + VERSION_DATE + "\n");

    MyLog_log(LOGLVL_QUIET, "quiet");
    LOGE("error\n");
    LOGW("warning\n");
    LOGI("info\n");
    LOGD("debug\n");

    MyExit_exit(EXITEVT_SUCCESS);
}
