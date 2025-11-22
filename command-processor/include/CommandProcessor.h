#ifndef COMMAND_PROCESSOR_H
#define COMMAND_PROCESSOR_H

#include "AbstractCommand.h"
#include <stack>

using namespace std;

class UndoCommand;
class RedoCommand;

class CommandProcessor {
public:
    CommandProcessor();
    virtual ~CommandProcessor() {}
    
    void do_cmd(AbstractCommand* cmd);
    
    // Allow undo/redo commands access to private methods
    friend class UndoCommand;
    friend class RedoCommand;
    
private:
    void undoLastCmd();
    void redoLastUndone();
    
    stack<AbstractCommand*> doneStack;
    stack<AbstractCommand*> undoneStack;
};

#endif // COMMAND_PROCESSOR_H
