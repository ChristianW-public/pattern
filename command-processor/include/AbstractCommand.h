#ifndef ABSTRACT_COMMAND_H
#define ABSTRACT_COMMAND_H

#include <string>


using namespace std;

class AbstractCommand
{
public:
    enum CmdType
    {
        no_change,
        normal,
        no_undo
    };
    
    virtual ~AbstractCommand();
    virtual void doit() = 0;
    virtual void undo() = 0;
    CmdType getType() const { return type; }
    virtual string getName() const { return "NONAME"; }

protected:
    CmdType type;
    AbstractCommand(CmdType t = no_change) : type(t) {}
};

#endif // ABSTRACT_COMMAND_H