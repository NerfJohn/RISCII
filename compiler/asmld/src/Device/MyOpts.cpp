//==============================================================================
// MyOpts.cpp
//==============================================================================

#include <string.h>
#include <utility>
#include "Device/MyLog.h"

#include "Device/MyOpts.h"

using namespace std;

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
// (De)Constructors (Constructor).
CliResult::CliResult(CliOpt_e const type, std::string const arg, std::string const value) {
    // Init.
    m_type  = type;
    m_arg   = arg;
    m_value = value;

    LOGE("CON %s %s", m_arg.c_str(), m_value.c_str());
}

//==============================================================================
// (De)Constructors (Move).
CliResult::CliResult(CliResult&& src) {
    // Init by stealing.
    m_type  = exchange(src.m_type, CLIOPT_UNKNOWN);
    m_arg   = exchange(src.m_arg, "(moved)");
    m_value = exchange(src.m_value, "(moved)");

    // TEMP
    LOGE("MOVE %s %s", m_arg.c_str(), m_value.c_str());
    m_arg = "Moved";
}

//==============================================================================
// (De)Constructors (Move).
CliResult& CliResult::operator=(CliResult&& src) {
    // Self copy guard.
    if (this == &src) {return *this;}

    // Init by stealing. // NOTE: would free dst, steal src, and null src for pointers.
    m_type  = exchange(src.m_type, CLIOPT_UNKNOWN);
    m_arg   = exchange(src.m_arg, "(moved)");
    m_value = exchange(src.m_value, "(moved)");

    // TEMP
    LOGE("MOVE ASSIGN %s %s", m_arg.c_str(), m_value.c_str());
    m_arg = "Moved";

    // Return.
    return *this;
}

//==============================================================================
// (De)Constructors (Copy).
CliResult::CliResult(CliResult const& src) {
    // Init.
    m_type  = src.m_type;
    m_arg   = src.m_arg;
    m_value = src.m_value;

    // TEMP
    LOGE("COPY %s %s", m_arg.c_str(), m_value.c_str());
    m_arg = "Copied";
}

//==============================================================================
// (De)Constructors (Copy).
CliResult& CliResult::operator=(CliResult const& src) {
    // Self copy guard.
    if (this == &src) {return *this;}

    // Copy. // NOTE: would free dst + deep copy src for pointers.
    m_type  = src.m_type;
    m_arg   = src.m_arg;
    m_value = src.m_value;

    // TEMP
    LOGE("COPY ASSIGN %s %s", m_arg.c_str(), m_value.c_str());
    m_arg = "Copied";

    // Return.
    return *this;
}

//==============================================================================
// (De)Constructors (Deconstructor).
CliResult::~CliResult() {
    // TEMP
    LOGE("DCON %s %s", m_arg.c_str(), m_value.c_str());
}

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
    }

    // Return.
    return res;
}
