// Dummy

#define VERSION_NUMBER "v0.0.1"
#define VERSION_HASH   "devbuild"
#define VERSION_DATE   "2026-12-29"

#include "Device/MyExit.h"
#include "Device/MyLog.h"

int main(int argc, char* argv[]) {
    LogLvl_e log = LOGLVL_WARNING;
    if (argc > 1) {
        log = (LogLvl_e)(atoi((argv[1])));
    }
    MyLog_setLevel(log);
    MyLog_setWarnAsError(true);

    LOGE(std::string("SVER ") + VERSION_NUMBER + "\n");
    LOGE(std::string("SVER ") + VERSION_HASH + "\n");
    LOGE(std::string("SVER ") + VERSION_DATE + "\n");

    LOGE("CVER: %s\n", VERSION_NUMBER);
    LOGE("CVER: %s\n", VERSION_HASH);
    LOGE("CVER: %s\n", VERSION_DATE);

    MyLog_log(LOGLVL_QUIET, "quiet");
    LOGE("error\n");
    LOGW("warning\n");
    LOGI("info\n");
    LOGD("debug\n");

    LOGE(std::string("string E"));
    LOGE("fmt %s", "E");
    LOGE("cstr E");
    LOGNE(std::string("string F"));
    LOGNE("fmt %s", "F");
    LOGNE("cstr F");

    MyLog_log((LogLvl_e)(10), "msh");

    LOGNE("Warnings = %d, Errors = %d", MyLog_getWrnCnt(), MyLog_getErrCnt());

    printf("%d", MyLog_getErrCnt());

    MyExit_exit(EXITEVT_SUCCESS);
}
