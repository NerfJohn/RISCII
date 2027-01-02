//==============================================================================
// MyOpts.cpp
//==============================================================================

#include <string.h>
#include "Cli/include/CliOpt_e.h"
#include "Common/include/MyLog.h"

#include "Cli/include/MyOpts.h"

using namespace std;

//==============================================================================

// Prefix used to identify flags.
#define MYOPTS_FLAG_PREFIX '-'

//==============================================================================
// Internal type for storing flag information.
typedef struct {
    CliOpt_e       m_type; // type of flag
    string         m_flag; // flag (w/o prefix)
    vector<string> m_opts; // value options (if option flag)
} MyOptRecord_t;

//==============================================================================

// Record of flags.
static vector<MyOptRecord_t> s_records;

//==============================================================================
// Add CLI flag to parsing. Returns true on success.
bool MyOpts_addLonerFlag(std::string const flag) {
    // Result.
    bool res = true;

    // "Trim" prefix.
    char const* trimFlag = flag.c_str();
    while ((*trimFlag != '\0') && (*trimFlag == MYOPTS_FLAG_PREFIX)) {trimFlag++;}

    // Add (if new).
    for (MyOptRecord_t record : s_records) {
        if (strcmp(record.m_flag.c_str(), trimFlag) == 0) {
            res = false; 
            break;
        }
    }
    if (true == res) {s_records.push_back({CLIOPT_LONER, trimFlag, {}});}

    // TEMP.
    for (MyOptRecord_t i : s_records) {
        LOGE("{%d, %s, %d}", i.m_type, i.m_flag.c_str(), i.m_opts.size());
        for (string s : i.m_opts) {LOGE("  %s", s.c_str());}
    }

    // Return.
    return res;
}

//==============================================================================
// Add CLI flag to parsing. Returns true on success.
bool MyOpts_addOptionFlag(std::string const flag, std::vector<std::string> opts) {
    // Result.
    bool res = true;

    // "Trim" prefix.
    char const* trimFlag = flag.c_str();
    while ((*trimFlag != '\0') && (*trimFlag == MYOPTS_FLAG_PREFIX)) {trimFlag++;}

    // Add (if new).
    for (MyOptRecord_t record : s_records) {
        if (strcmp(record.m_flag.c_str(), trimFlag) == 0) {
            res = false; 
            break;
        }
    }
    if (true == res) {s_records.push_back({CLIOPT_LONER, trimFlag, opts});}

    // TEMP.
    for (MyOptRecord_t i : s_records) {
        LOGE("{%d, %s, %d}", i.m_type, i.m_flag.c_str(), i.m_opts.size());
        for (string s : i.m_opts) {LOGE("  %s", s.c_str());}
    }

    // Return.
    return res;
}
