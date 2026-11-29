//==============================================================================
// MyLog.h
//==============================================================================

#ifndef DEVICE_MYLOG_H_
#define DEVICE_MYLOG_H_

#include <stdint.h>
#include <string>

//==============================================================================

// Macros for usage convenience.
#define LOGE(msg, ...) MyLog_log(LOGLVL_ERROR, msg, ##__VA_ARGS__)
#define LOGW(msg, ...) MyLog_log(LOGLVL_WARNING, msg, ##__VA_ARGS__)
#define LOGI(msg, ...) MyLog_log(LOGLVL_INFO, msg, ##__VA_ARGS__)
#define LOGD(msg, ...) MyLog_log(LOGLVL_DEBUG, msg, ##__VA_ARGS__)

//==============================================================================
// Enum for defining the different levels of logging.
typedef enum {
    LOGLVL_QUIET   = 0,
    LOGLVL_ERROR   = 1,
    LOGLVL_WARNING = 2,
    LOGLVL_INFO    = 3,
    LOGLVL_DEBUG   = 4
} LogLvl_e;

//==============================================================================

// Set the log level (affects future logs).
void MyLog_setLevel(LogLvl_e lvl);

// Log a message at a given level.
void MyLog_log(LogLvl_e lvl, const char* msg, ...);
void MyLog_log(LogLvl_e lvl, std::string msg);

// Get number of logged warnings (since runtime).
uint32_t MyLog_getWrnCnt(void);

// Get number of logged errors (since runtime).
uint32_t MyLog_getErrCnt(void);

#endif // DEVICE_MYLOG_H_
