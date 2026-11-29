//==============================================================================
// MyLog.cpp
//==============================================================================

#include <cstdarg>
#include <cstdio>
#include "Device/MyExit.h"

#include "Device/MyLog.h"

using namespace std;

//==============================================================================

// "Static Private" variables.
static LogLvl_e s_logLvl = LOGLVL_INFO;
static uint32_t s_wrnCnt = 0;
static uint32_t s_errCnt = 0;

//==============================================================================
// Set the log level (affects future logs).
void MyLog_setLevel(LogLvl_e lvl) {
    // No bounds check- I too like to live dangerously.
    s_logLvl = lvl;
}

//==============================================================================
// Log a message at a given level.
void MyLog_log(LogLvl_e lvl, const char* fmt, ...) {
    // "Skip" button.
    bool keepGoing = true;

    // Skip if 1) silenced 2) set level too low or 3) "print silent"
    if (LOGLVL_QUIET == s_logLvl) {keepGoing = false;}
    if (s_logLvl     <  lvl     ) {keepGoing = false;}
    if (LOGLVL_QUIET == lvl     ) {keepGoing = false;}

    // Determine header/counts.
    string hdr = "";
    if (keepGoing) {
        switch (lvl) {
            case LOGLVL_ERROR:   hdr = "[ERR] "; s_errCnt++; break;
            case LOGLVL_WARNING: hdr = "[WRN] "; s_wrnCnt++; break;
            case LOGLVL_INFO:    hdr = "[INF] ";             break;
            case LOGLVL_DEBUG:   hdr = "[DBG] ";             break;
        }
    }

    // Log (or freak out).
    if (keepGoing) {
        if (0 >= hdr.length()) {
            // Logging mech itself is screwed up- assert.
            printf("ASSERT! MYLOG_LOG() UNKNOWN LEVEL (=%d)\n", lvl);
            MyExit_exit(EXITEVT_ASSERT);
        }
        else {
            // Log the message.
            va_list args;
            va_start(args, fmt);
            vprintf(fmt, args);
            va_end(args);
        }
    }
}

//==============================================================================
// Log a message at a given level.
void MyLog_log(LogLvl_e lvl, std::string msg) {
    MyLog_log(lvl, msg.c_str());
}

//==============================================================================
// Get number of logged warnings (since runtime).
uint32_t MyLog_getWrnCnt(void) {
    return s_wrnCnt;
}

//==============================================================================
// Get number of logged errors (since runtime).
uint32_t MyLog_getErrCnt(void) {
    return s_errCnt;
}
