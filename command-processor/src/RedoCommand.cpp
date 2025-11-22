#include "RedoCommand.h"
#include "CommandProcessor.h"

RedoCommand::RedoCommand(CommandProcessor* cp) 
    : AbstractCommand(no_change), theCP(cp) {
}

void RedoCommand::doit() {
    theCP->redoLastUndone();
}
