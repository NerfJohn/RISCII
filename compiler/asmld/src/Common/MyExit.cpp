//==============================================================================
// MyExit.cpp
//==============================================================================

#include <stdlib.h>

#include "Common/include/MyExit.h"

using namespace std;

//==============================================================================
// Exit program execution (does NOT return).
void MyExit_exit(ExitEvt_e code) {
    // So long, farewell, Auf Wiedersehen, Goodbye...
    exit(code);
}
