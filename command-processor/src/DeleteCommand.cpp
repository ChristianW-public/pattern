#include "DeleteCommand.h"

using namespace std;

DeleteCommand::DeleteCommand(TEDDY* t, int start, int end)
    : AbstractCommand(normal), myText(t), from(start), to(end) {
}

void DeleteCommand::doit() {
    delstr = myText->deleteText(from, to);
}

void DeleteCommand::undo() {
    myText->insertText(delstr, from);
}

string DeleteCommand::getName() const {
    return "DELETE " + delstr;
}
