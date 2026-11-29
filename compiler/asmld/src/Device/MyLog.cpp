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
void MyLog_log(LogLvl_e lvl, const char* msg, ...) {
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
            ASSERT(false, "MyLog_log() with Unknown level (=%d)", lvl);
        }
        else {
            // Log the message.
            va_list args;
            va_start(args, msg);
            vprintf((hdr + msg).c_str(), args);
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
// Run assert check- logging (exiting as) assert if false.
void MyLog_assert(bool cond, const char* msg, ...) {
    // Log assert as able (at level of ERROR).
    if ((false == cond) && (LOGLVL_ERROR <= s_logLvl)) {
        string hdr = "ASRT! ";
        va_list args;
        va_start(args, msg);
        vprintf((hdr + msg + "\n").c_str(), args); // always a newline
        va_end(args);
    }

    // Exit on failure.
    if (false == cond) {MyExit_exit(EXITEVT_ASSERT);}
}

//==============================================================================
// Run assert check- logging (exiting as) assert if false.
void MyLog_assert(bool cond, std::string msg) {
    MyLog_assert(cond, msg.c_str());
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
