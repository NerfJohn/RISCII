//==============================================================================
// CliOpt_e.h
//==============================================================================

#ifndef CLI_CLIOPT_E_H_
#define CLI_CLIOPT_E_H_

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

#endif // CLI_CLIOPT_E_H_
