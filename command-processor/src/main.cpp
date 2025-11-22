#include "CommandProcessor.h"
#include "TEDDY.h"
#include "DeleteCommand.h"
#include "UndoCommand.h"
#include "RedoCommand.h"
#include <iostream>
#include <memory>

using namespace std;

void printText(const TEDDY& text) {
    cout << "Aktueller Text: \"" << text.getText() << "\"" << endl;
}

int main() {
    cout << "=== Command Processor Pattern Demo ===" << endl << endl;
    
    // Receiver (Text-Dokument) erstellen
    TEDDY* document = new TEDDY("Hallo Welt! Das ist ein Test.");
    cout << "Initialer Text: ";
    printText(*document);
    cout << endl;
    
    // Invoker (Command Processor) erstellen
    CommandProcessor* processor = new CommandProcessor();
    
    // Test 1: "Welt" löschen
    cout << "--- Test 1: 'Welt' löschen (Zeichen 6-10) ---" << endl;
    AbstractCommand* deleteCmd1 = new DeleteCommand(document, 6, 10);
    processor->do_cmd(deleteCmd1);
    printText(*document);
    cout << endl;
    
    // Test 2: " Das" löschen
    cout << "--- Test 2: ' Das' löschen (Zeichen 7-11) ---" << endl;
    AbstractCommand* deleteCmd2 = new DeleteCommand(document, 7, 11);
    processor->do_cmd(deleteCmd2);
    printText(*document);
    cout << endl;
    
    // Test 3: Letzten Befehl rückgängig machen
    cout << "--- Test 3: Rückgängig ---" << endl;
    AbstractCommand* undoCmd = new UndoCommand(processor);
    processor->do_cmd(undoCmd);
    printText(*document);
    cout << endl;
    
    // Test 4: Nochmals rückgängig machen
    cout << "--- Test 4: Nochmals rückgängig ---" << endl;
    undoCmd = new UndoCommand(processor);
    processor->do_cmd(undoCmd);
    printText(*document);
    cout << endl;
    
    // Test 5: Wiederherstellen
    cout << "--- Test 5: Wiederherstellen ---" << endl;
    AbstractCommand* redoCmd = new RedoCommand(processor);
    processor->do_cmd(redoCmd);
    printText(*document);
    cout << endl;
    
    // Test 6: " ist ein Test." löschen
    cout << "--- Test 6: ' ist ein Test.' löschen (Zeichen 11-27) ---" << endl;
    AbstractCommand* deleteCmd3 = new DeleteCommand(document, 11, 27);
    processor->do_cmd(deleteCmd3);
    printText(*document);
    cout << endl;
    
    // Test 7: Versuch wiederherzustellen (sollte fehlschlagen - Redo-Stack geleert)
    cout << "--- Test 7: Versuch wiederherzustellen (sollte fehlschlagen) ---" << endl;
    redoCmd = new RedoCommand(processor);
    processor->do_cmd(redoCmd);
    printText(*document);
    cout << endl;
    
    // Test 8: Rückgängig
    cout << "--- Test 8: Rückgängig ---" << endl;
    undoCmd = new UndoCommand(processor);
    processor->do_cmd(undoCmd);
    printText(*document);
    cout << endl;
    
    // Test 9: Rückgängig
    cout << "--- Test 9: Rückgängig ---" << endl;
    undoCmd = new UndoCommand(processor);
    processor->do_cmd(undoCmd);
    printText(*document);
    cout << endl;
    
    // Test 10: Nochmals rückgängig versuchen (sollte fehlschlagen - nichts mehr da)
    cout << "--- Test 10: Nochmals rückgängig versuchen (sollte fehlschlagen) ---" << endl;
    undoCmd = new UndoCommand(processor);
    processor->do_cmd(undoCmd);
    printText(*document);
    cout << endl;
    
    cout << "=== Demo abgeschlossen ===" << endl;
    
    // Aufräumen
    delete document;
    delete processor;
    
    return 0;
}
