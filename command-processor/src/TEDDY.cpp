#include "TEDDY.h"

using namespace std;

string TEDDY::deleteText(int from, int to) {
    string deletedText = theText.substr(from, to - from);
    theText.erase(from, to - from);
    return deletedText;
}

void TEDDY::insertText(const string& text, int pos) {
    theText.insert(pos, text);
}
