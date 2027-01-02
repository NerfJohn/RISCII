//==============================================================================
// MyLog.cpp
//==============================================================================

#include <cstdarg>
#include <cstdio>
#include "Common/include/MyExit.h"

#include "Common/include/MyLog.h"

using namespace std;

//==============================================================================

// "Static Private" variables.
static LogLvl_e s_logLvl   = LOGLVL_WARNING;
static uint32_t s_wrnCnt   = 0;
static uint32_t s_errCnt   = 0;
static bool     s_wrnAsErr = false;

//==============================================================================
// Set the log level (affects future logs). Returns true on taking effect.
bool MyLog_setLevel(LogLvl_e lvl) {
    // Only accept changes within bounds.
    if ((LOGLVL_MIN <= lvl) && (LOGLVL_MAX >= lvl)) {s_logLvl = lvl; return true;}
    else                                            {                return false;}
}

//==============================================================================
// Sets treating warnings as errors (with respect to logging- not counts).
void MyLog_setWarnAsError(bool wrnAsErr) {
    s_wrnAsErr = wrnAsErr;
}

//==============================================================================
// Log a message at a given level. Still counts un-logged warnings/errors.
void MyLog_log(LogLvl_e lvl, const char* msg, ...) {
    // "Skip" button.
    bool keepGoing = true;

    // Count warnings/errors regardless of logging.
    if (LOGLVL_ERROR   == lvl) {s_errCnt++;}
    if (LOGLVL_WARNING == lvl) {s_wrnCnt++;}

    // Skip if 1) silenced 2) set level too low or 3) "print silent".
    LogLvl_e likeLvl = (s_wrnAsErr && (LOGLVL_WARNING == lvl)) ? LOGLVL_ERROR : lvl;
    if (LOGLVL_QUIET == s_logLvl) {keepGoing = false;}
    if (s_logLvl     <  likeLvl ) {keepGoing = false;}
    if (LOGLVL_QUIET == likeLvl ) {keepGoing = false;}

    // Determine header (based strictly on type).
    string hdr = "";
    if (keepGoing) {
        switch (lvl) {
            case LOGLVL_ERROR:   hdr = "[ERR] "; break;
            case LOGLVL_WARNING: hdr = "[WRN] "; break;
            case LOGLVL_INFO:    hdr = "[INF] "; break;
            case LOGLVL_DEBUG:   hdr = "[DBG] "; break;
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
// Log a message at a given level. Still counts un-logged warnings/errors.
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
