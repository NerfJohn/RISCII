//==============================================================================
// CliResult.h
//==============================================================================

#ifndef CLI_CLIRESULT_H_
#define CLI_CLIRESULT_H_

#include <string>
#include "Cli/include/CliOpt_e.h"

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

#endif // CLI_CLIRESULT_H_
