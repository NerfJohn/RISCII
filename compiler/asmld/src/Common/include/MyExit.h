//==============================================================================
// MyExit.h
//==============================================================================

#ifndef COMMON_MYEXIT_H_
#define COMMON_MYEXIT_H_

//==============================================================================
// Enum for defining the different reasons for exiting the program.
typedef enum {
    EXITEVT_SUCCESS = 0,
    EXITEVT_ASSERT  = 1
} ExitEvt_e;

//==============================================================================

// Exit program execution (does NOT return).
void MyExit_exit(ExitEvt_e code);

#endif // COMMON_MYEXIT_H_
