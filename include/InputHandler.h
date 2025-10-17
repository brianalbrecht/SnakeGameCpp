#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include "Direction.h"

class InputHandler {
public:
    InputHandler();
    ~InputHandler();
    
    void init();
    void cleanup();
    Direction getInput();
    bool hasInput();

private:
    void setupNonBlockingInput();
    void restoreInput();
    
#ifdef WINDOWS_PLATFORM
    void* hStdin_;
    unsigned long originalMode_;
#endif
};

#endif // INPUT_HANDLER_H

