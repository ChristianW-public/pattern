#ifndef UNDO_COMMAND_H
#define UNDO_COMMAND_H

#include "AbstractCommand.h"
using namespace std;

class CommandProcessor;

class UndoCommand : public AbstractCommand {
public:
    UndoCommand(CommandProcessor* cp);
    virtual ~UndoCommand() {}
    
    void doit() override;
    void undo() override {}  // Undo doesn't need undo
    string getName() const override { return "UNDO"; }
    
private:
    CommandProcessor* theCP;
};

#endif // UNDO_COMMAND_H
