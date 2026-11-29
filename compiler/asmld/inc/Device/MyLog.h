//==============================================================================
// MyLog.h
//==============================================================================

#ifndef DEVICE_MYLOG_H_
#define DEVICE_MYLOG_H_

#include <stdint.h>
#include <string>

//==============================================================================

// Macros for usage convenience.
#define LOGE(msg, ...) MyLog_log(LOGLVL_ERROR,   msg, ##__VA_ARGS__)
#define LOGW(msg, ...) MyLog_log(LOGLVL_WARNING, msg, ##__VA_ARGS__)
#define LOGI(msg, ...) MyLog_log(LOGLVL_INFO,    msg, ##__VA_ARGS__)
#define LOGD(msg, ...) MyLog_log(LOGLVL_DEBUG,   msg, ##__VA_ARGS__)

#define LOGNE(msg, ...) MyLog_log(LOGLVL_ERROR,   (std::string(msg) + "\n").c_str(), ##__VA_ARGS__)
#define LOGNW(msg, ...) MyLog_log(LOGLVL_WARNING, (std::string(msg) + "\n").c_str(), ##__VA_ARGS__)
#define LOGNI(msg, ...) MyLog_log(LOGLVL_INFO,    (std::string(msg) + "\n").c_str(), ##__VA_ARGS__)
#define LOGND(msg, ...) MyLog_log(LOGLVL_DEBUG,   (std::string(msg) + "\n").c_str(), ##__VA_ARGS__)

#define ASSERT(cond, msg, ...) MyLog_assert(cond, msg, ##__VA_ARGS__)

//==============================================================================
// Enum for defining the different levels of logging.
typedef enum {
    // Values.
    LOGLVL_QUIET   = 0,
    LOGLVL_ERROR   = 1,
    LOGLVL_WARNING = 2,
    LOGLVL_INFO    = 3,
    LOGLVL_DEBUG   = 4,

    // Evals.
    LOGLVL_MIN = LOGLVL_QUIET,
    LOGLVL_MAX = LOGLVL_DEBUG
} LogLvl_e;

//==============================================================================

// Set the log level (affects future logs). Returns true on taking effect.
bool MyLog_setLevel(LogLvl_e lvl);

// Sets treating warnings as errors (with respect to logging- not counts).
void MyLog_setWarnAsError(bool wrnAsErr);

// Log a message at a given level. Still counts un-logged warnings/errors.
void MyLog_log(LogLvl_e lvl, const char* msg, ...);
void MyLog_log(LogLvl_e lvl, std::string msg);

// Run assert check- logging (exiting as) assert if false.
void MyLog_assert(bool cond, const char* msg, ...);
void MyLog_assert(bool cond, std::string msg);

// Get number of logged warnings (since runtime).
uint32_t MyLog_getWrnCnt(void);

// Get number of logged errors (since runtime).
uint32_t MyLog_getErrCnt(void);

#endif // DEVICE_MYLOG_H_
