//==============================================================================
// MyOpts.h
//==============================================================================

#ifndef DEVICE_MYOPTS_H_
#define DEVICE_MYOPTS_H_

#include <string>

//==============================================================================
// Enum for defining types of CLI options + output on resolution.
typedef enum {
    // Input/Output Options.
    CLIOPT_LONER   = 0,
    CLIOPT_OPTION  = 1,

    // Output Options.
    CLIOPT_FILE    = 3,
    CLIOPT_UNKNOWN = 4,
    CLIOPT_NOT_ANS = 5,
    CLIOPT_MISSING = 6
} CliOpt_e;

//==============================================================================
// Result produced from parsing CLI arguments.
class CliResult {
public:
    // Result (public for ease of editing).
    CliOpt_e    m_type;  // type of argument (or error)
    std::string m_arg;   // argument evaluated
    std::string m_value; // option's value (valid or invalid)
 
    // (De)Constructors.
    CliResult(CliOpt_e const type, std::string const arg, std::string const value = ""); // Rule of 6 (all below)
    CliResult(CliResult&& src);                                                          // Rule of 5 (all below)
    CliResult& operator=(CliResult&& src);
    CliResult(CliResult const& src);                                                     // Rule of 3 (all below)
    CliResult& operator=(CliResult const& src);
    ~CliResult();
    // (Nothing)                                                                         // Rule of 0
};

#endif // DEVICE_MYOPTS_H_
