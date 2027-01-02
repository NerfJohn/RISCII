//==============================================================================
// MyOpts.h
//==============================================================================

#ifndef CLI_MYOPTS_H_
#define CLI_MYOPTS_H_

#include <string>
#include <vector>

//==============================================================================

// Add CLI flag to parsing. Returns true on success.
bool MyOpts_addLonerFlag(std::string const flag);
bool MyOpts_addOptionFlag(std::string const flag, std::vector<std::string> opts);

#endif // CLI_MYOPTS_H_
