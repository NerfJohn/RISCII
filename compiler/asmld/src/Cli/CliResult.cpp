//==============================================================================
// CliResult.cpp
//==============================================================================

#include <utility>
#include "Common/include/MyLog.h"

#include "Cli/include/CliResult.h"

using namespace std;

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
