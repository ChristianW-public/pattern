#include "UndoCommand.h"
#include "CommandProcessor.h"

UndoCommand::UndoCommand(CommandProcessor* cp) 
    : AbstractCommand(no_change), theCP(cp) {
}

void UndoCommand::doit() {
    theCP->undoLastCmd();
}

