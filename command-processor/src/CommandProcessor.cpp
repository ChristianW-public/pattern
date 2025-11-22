#include "CommandProcessor.h"
#include <iostream>

using namespace std;

CommandProcessor::CommandProcessor() {
    // Konstruktor - Stacks werden automatisch initialisiert
}

void CommandProcessor::do_cmd(AbstractCommand* cmd) {
    cmd->doit();
    
    switch (cmd->getType()) {
        case AbstractCommand::normal:
            doneStack.push(cmd);
            // Redo-Stack leeren, wenn neuer Befehl ausgeführt wird
            while (!undoneStack.empty()) {
                delete undoneStack.top();
                undoneStack.pop();
            }
            break;
            
        case AbstractCommand::no_undo:
            // Beide Stacks für no_undo Befehle leeren
            while (!doneStack.empty()) {
                delete doneStack.top();
                doneStack.pop();
            }
            while (!undoneStack.empty()) {
                delete undoneStack.top();
                undoneStack.pop();
            }
            delete cmd;
            break;
            
        case AbstractCommand::no_change:
            // no_change Befehle nicht speichern
            delete cmd;
            break;
    }
}

void CommandProcessor::undoLastCmd() {
    if (!doneStack.empty()) {
        AbstractCommand* last = doneStack.top();
        doneStack.pop();
        
        last->undo();
        undoneStack.push(last);
        
        cout << "Rückgängig gemacht: " << last->getName() << endl;
    } else {
        cout << "Nichts rückgängig zu machen!" << endl;
    }
}

void CommandProcessor::redoLastUndone() {
    if (!undoneStack.empty()) {
        AbstractCommand* last = undoneStack.top();
        undoneStack.pop();
        
        last->doit();
        doneStack.push(last);
        
        cout << "Wiederhergestellt: " << last->getName() << endl;
    } else {
        cout << "Nichts wiederherzustellen!" << endl;
    }
}
