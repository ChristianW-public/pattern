#ifndef REDO_COMMAND_H
#define REDO_COMMAND_H

#include "AbstractCommand.h"

using namespace std;

class CommandProcessor;

class RedoCommand : public AbstractCommand {
public:
    RedoCommand(CommandProcessor* cp);
    virtual ~RedoCommand() {}
    
    void doit() override;
    void undo() override {}  // Redo doesn't need undo
    string getName() const override { return "REDO"; }
    
private:
    CommandProcessor* theCP;
};

#endif // REDO_COMMAND_H
