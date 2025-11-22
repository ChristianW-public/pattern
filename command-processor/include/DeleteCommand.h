#ifndef DELETE_COMMAND_H
#define DELETE_COMMAND_H

#include "AbstractCommand.h"
#include "TEDDY.h"
#include <string>

using namespace std;

class DeleteCommand : public AbstractCommand {
public:
    DeleteCommand(TEDDY* t, int start, int end);
    virtual ~DeleteCommand() {}
    
    void doit() override;
    void undo() override;
    string getName() const override;
    
private:
    TEDDY* myText;
    int from;
    int to;
    string delstr;
};

#endif // DELETE_COMMAND_H
