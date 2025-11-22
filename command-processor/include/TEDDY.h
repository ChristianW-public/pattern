#ifndef TEDDY_H
#define TEDDY_H

#include <string>

using namespace std;

class TEDDY {
public:
    TEDDY() : theText("") {}
    TEDDY(const string& text) : theText(text) {}
    
    string deleteText(int from, int to);
    void insertText(const string& text, int pos);
    string getText() const { return theText; }
    void setText(const string& text) { theText = text; }
    
private:
    string theText;
};

#endif // TEDDY_H
