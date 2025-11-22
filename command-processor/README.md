# Command Processor Pattern - Implementierung

## Überblick

Diese Implementierung demonstriert das **Command Processor Pattern** aus dem Buch **"Pattern-Oriented Software Architecture - A System of Patterns"** von Frank Buschmann, Regine Meunier, Hans Rohnert, Peter Sommerlad und Michael Stal (auch bekannt als POSA Band 1).

Das Command Processor Pattern entkoppelt die Anforderung zur Ausführung einer Funktion von deren tatsächlicher Ausführung. Es ermöglicht die Verwaltung von Befehlen, einschließlich Undo/Redo-Funktionalität, Logging, und Transaktionsverwaltung.

## Referenz zum POSA-Buch

Diese Implementierung basiert direkt auf den **Code-Fragmenten und der Beschreibung** aus dem POSA-Buch:

- **Kapitel**: Command Processor (Kapitel 3.3 in POSA Band 1)
- **Seiten**: ca. 277-296
- **Intent**: "Separate the request for a service from its execution. Schedule and execute requests in a controlled manner."

Die Implementierung folgt der im Buch beschriebenen Struktur mit:
- `AbstractCommand` als Basisklasse für alle Befehle (entspricht dem "Command" im POSA-Diagramm)
- `CommandProcessor` als zentrale Verwaltungseinheit (entspricht dem "CommandProcessor" im POSA-Diagramm)
- Konkreten Befehlen wie `DeleteCommand`
- Undo/Redo-Mechanismus mit zwei Stacks (wie im Buch beschrieben)
- Befehlstypen (`normal`, `no_undo`, `no_change`) zur Steuerung des Verhaltens

## Architektur

### Hauptkomponenten

```
┌─────────────────────────────────────────────────────┐
│                  Command Processor                  │
│  ┌────────────┐              ┌────────────┐         │
│  │ Done Stack │              │Undo Stack  │         │
│  └────────────┘              └────────────┘         │
└─────────────────────────────────────────────────────┘
           │                           │
           │ verwaltet                 │
           ▼                           ▼
    ┌──────────────────────────────────────┐
    │       Abstract Command               │
    │  + doit()                            │
    │  + undo()                            │
    │  + getType(): CmdType                │
    └──────────────────────────────────────┘
                   △
                   │ erbt von
         ┌─────────┴─────────┬─────────────┐
         │                   │             │
    ┌────────────┐    ┌─────────────┐  ┌─────────────┐
    │DeleteCmd   │    │ UndoCommand │  │RedoCommand  │
    └────────────┘    └─────────────┘  └─────────────┘
         │
         │ operiert auf
         ▼
    ┌────────────┐
    │ TEDDY_Text │ (Receiver)
    └────────────┘
```

### Klassenstruktur

#### 1. **AbstractCommand** (Basisklasse)
Definiert die Schnittstelle für alle Befehle gemäß dem POSA-Pattern.

```cpp
class AbstractCommand {
public:
    enum CmdType {
        no_change,  // Befehl ändert nichts (z.B. fehlgeschlagene Befehle)
        normal,     // Normaler Befehl mit Undo-Funktionalität
        no_undo     // Befehl ohne Undo (z.B. Speichern)
    };
    
    virtual void doit();   // Befehl ausführen
    virtual void undo();   // Befehl rückgängig machen
    CmdType getType();     // Befehlstyp zurückgeben
    virtual string getName(); // Name für Logging
};
```

**POSA-Referenz**: Diese Klasse entspricht der abstrakten Command-Klasse im Buch (Seite 284). Der CmdType-Mechanismus implementiert die im Buch beschriebene Kategorisierung von Befehlen.

#### 2. **CommandProcessor** (Zentrale Verwaltung)
Verwaltet die Ausführung und Historie von Befehlen mit zwei Stacks.

```cpp
class CommandProcessor {
public:
    void do_cmd(AbstractCommand* cmd);
    
private:
    void undoLastCmd();
    void redoLastUndone();
    
    stack<AbstractCommand*> doneStack;    // Ausgeführte Befehle
    stack<AbstractCommand*> undoneStack;  // Rückgängig gemachte Befehle
};
```

**POSA-Referenz**: Diese Klasse implementiert den CommandProcessor aus dem POSA-Buch (Seite 282-286). Die zwei-Stack-Architektur für Undo/Redo wird explizit im Buch beschrieben.

**Verhaltenslogik** (direkt aus POSA):
- **normal**: Befehl wird auf `doneStack` gelegt, `undoneStack` wird geleert
- **no_undo**: Beide Stacks werden geleert, Befehl wird gelöscht
- **no_change**: Befehl wird sofort gelöscht, Stacks bleiben unverändert

#### 3. **DeleteCommand** (Konkreter Befehl)
Implementiert das Löschen von Text mit Undo-Funktionalität.

```cpp
class DeleteCommand : public AbstractCommand {
public:
    DeleteCommand(TEDDY_Text* t, int start, int end);
    void doit() override;   // Text löschen und speichern
    void undo() override;   // Gespeicherten Text wiederherstellen
    
private:
    TEDDY_Text* myText;     // Receiver
    int from, to;           // Position
    string delstr;          // Gelöschter Text für Undo
};
```

**POSA-Referenz**: Dies ist ein ConcreteCommand aus dem POSA-Beispiel (ähnlich dem DeleteCommand auf Seite 285-286).

#### 4. **UndoCommand & RedoCommand** (Meta-Befehle)
Spezielle Befehle für Undo/Redo-Operationen.

**POSA-Referenz**: Diese "Command auf Command"-Struktur wird im POSA-Buch als elegante Lösung für Undo/Redo vorgestellt (Seite 288-289). Statt spezieller Methoden werden Undo und Redo selbst als Befehle modelliert.

#### 5. **TEDDY_Text** (Receiver)
Der Receiver, der die eigentliche Geschäftslogik enthält.

```cpp
class TEDDY_Text {
public:
    TEDDY_Text(const string& initialText);
    void deleteText(int from, int to);
    void insertText(int pos, const string& text);
    string getText() const;
};
```

**POSA-Referenz**: Dies ist der Receiver aus dem Pattern (Seite 283). Er kennt das Command Pattern nicht und bietet nur die Kernfunktionalität.

## Befehlstypen (aus POSA)

Die drei Befehlstypen sind direkt aus dem POSA-Buch übernommen:

| Typ | Beschreibung | Stack-Verhalten | Beispiel |
|-----|--------------|-----------------|----------|
| **normal** | Standardbefehl mit Undo | Auf `doneStack`, `undoneStack` leeren | DeleteCommand |
| **no_undo** | Nicht rückgängig machbar | Beide Stacks leeren | SaveCommand (nicht implementiert) |
| **no_change** | Keine Änderung | Sofort löschen | Fehlgeschlagene Befehle |

## Bauen und Ausführen

### Voraussetzungen
- C++ Compiler (g++)
- Make

### Kompilieren

```bash
make
```

Dies erstellt das ausführbare Programm `build/main`.

### Ausführen

```bash
./build/main
```

### Aufräumen

```bash
make clean
```

## Verwendungsbeispiel

```cpp
// Receiver erstellen
TEDDY_Text* document = new TEDDY_Text("Hallo Welt!");

// CommandProcessor erstellen
CommandProcessor* processor = new CommandProcessor();

// Befehl erstellen und ausführen
AbstractCommand* deleteCmd = new DeleteCommand(document, 6, 10);
processor->do_cmd(deleteCmd);  // "Welt" wird gelöscht

// Rückgängig machen
AbstractCommand* undoCmd = new UndoCommand(processor);
processor->do_cmd(undoCmd);    // "Welt" wird wiederhergestellt

// Wiederherstellen
AbstractCommand* redoCmd = new RedoCommand(processor);
processor->do_cmd(redoCmd);    // "Welt" wird wieder gelöscht
```

## Beispielausgabe

```
=== Command Processor Pattern Demo ===

Initialer Text: "Hallo Welt! Das ist ein Test."

--- Test 1: 'Welt' löschen (Zeichen 6-10) ---
Aktueller Text: "Hallo ! Das ist ein Test."

--- Test 2: ' Das' löschen (Zeichen 6-10) ---
Aktueller Text: "Hallo  ist ein Test."

--- Test 3: Rückgängig ---
Rückgängig gemacht: DELETE from 6 to 10
Aktueller Text: "Hallo ! Das ist ein Test."

--- Test 4: Nochmals rückgängig ---
Rückgängig gemacht: DELETE from 6 to 10
Aktueller Text: "Hallo Welt! Das ist ein Test."

--- Test 5: Wiederherstellen ---
Wiederhergestellt: DELETE from 6 to 10
Aktueller Text: "Hallo ! Das ist ein Test."
```

## Vorteile des Patterns (aus POSA)

Wie im POSA-Buch beschrieben, bietet das Command Processor Pattern folgende Vorteile:

1. **Entkopplung**: Trennung zwischen Anforderung und Ausführung
2. **Flexibilität**: Einfaches Hinzufügen neuer Befehle
3. **Undo/Redo**: Integrierte Unterstützung für Befehlshistorie
4. **Scheduling**: Befehle können verzögert oder priorisiert werden
5. **Logging/Audit**: Alle Befehle können protokolliert werden
6. **Makros**: Befehle können zu Sequenzen kombiniert werden

## Nachteile (aus POSA)

Das POSA-Buch nennt auch die Liabilities:

1. **Overhead**: Jede Operation erfordert ein Command-Objekt
2. **Speicher**: Undo-Historie benötigt zusätzlichen Speicher
3. **Komplexität**: Zusätzliche Indirektion im Code

## Erweiterungsmöglichkeiten

Die POSA-Architektur ermöglicht folgende Erweiterungen:

- **Compound Commands**: Makros aus mehreren Befehlen (wie im Buch beschrieben)
- **Command Logging**: Persistente Speicherung der Befehlshistorie
- **Transaktionen**: Rollback bei Fehlern
- **Command Queuing**: Asynchrone Befehlsausführung
- **Priority Scheduling**: Priorisierung von Befehlen
- **Insert/Replace Commands**: Weitere Textoperationen

## Projektstruktur

```
command-processor/
├── include/                  # Header-Dateien
│   ├── AbstractCommand.h
│   ├── CommandProcessor.h
│   ├── DeleteCommand.h
│   ├── UndoCommand.h
│   ├── RedoCommand.h
│   └── TEDDY_Text.h
├── src/                      # Implementierungsdateien
│   ├── AbstractCommand.cpp
│   ├── CommandProcessor.cpp
│   ├── DeleteCommand.cpp
│   ├── UndoCommand.cpp
│   ├── RedoCommand.cpp
│   ├── TEDDY_Text.cpp
│   └── main.cpp
├── build/                    # Kompilierte Objekte (generiert)
├── Makefile                  # Build-Konfiguration
└── README.md                 # Diese Datei
```

## Literatur

**Hauptquelle:**
- Buschmann, F., Meunier, R., Rohnert, H., Sommerlad, P., & Stal, M. (1996). 
  *Pattern-Oriented Software Architecture - A System of Patterns*. 
  John Wiley & Sons. 
  **Kapitel 3.3: Command Processor**, Seiten 277-296.

**Zusätzliche Referenzen:**
- Gamma, E., Helm, R., Johnson, R., & Vlissides, J. (1994). 
  *Design Patterns: Elements of Reusable Object-Oriented Software*. 
  Addison-Wesley. (Command Pattern)

---

**Hinweis**: Diese Implementierung dient ausschließlich zu Lehr- und Lernzwecken und demonstriert die Konzepte aus dem POSA-Buch in praktischer Form.
