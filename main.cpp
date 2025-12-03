#include <iostream>
#include <vector>
#include <algorithm>
#include "Parser.h"
#include "Room.h"
#include "Item.h"
using namespace std;

class Game {
private:
    Parser* parser;           // Handles input commands
    Room* currentRoom;        // Current room the player is in
    vector<Item*> inventory;  // Player inventory
    int itemsCollected;       // Count of collected items
    vector<Room*> allRooms;   // Keep track of created rooms

public:
    Game() {
        parser = new Parser();
        currentRoom = nullptr;
        itemsCollected = 0;
        cout << "Initializing game...\n";
        createRooms();
    }

    ~Game() {
        // Delete allocated rooms and items
        for (Room* r : allRooms) delete r;
        for (Item* i : inventory) delete i;
        delete parser;
    }

    // Create rooms, exits, and items
    void createRooms() {
        cout << "Creating rooms...\n";

        Room* outside = new Room("outside the main entrance of the university");
        Room* theatre = new Room("in a lecture theatre");
        Room* coffee = new Room("in the campus coffee house");
        Room* lab = new Room("in a computing lab");
        Room* office = new Room("in the faculty office");

        allRooms = { outside, theatre, coffee, lab, office };

        // Set exits for rooms
        theatre->setExit("west", outside);
        theatre->setExit("east", office);
        lab->setExit("south", coffee);

        // Add items to rooms
OBOBOB        outside->addItem(new Item("Umbrella", "A small, portable umbrella"));
        outside->addItem(new Item("Book", "A thick textbook"));
OBOBOB        theatre->addItem(new Item("Pen", "A blue ink pen"));
        theatre->addItem(new Item("Notebook", "A blank notebook"));
        lab->addItem(new Item("Screwdriver", "A standard screwdriver"));
        lab->addItem(new Item("Laptop", "A sleek black laptop"));
OBOBOB
        currentRoom = outside; // Start game outside
    }

    // Print welcome message
OBOBOB    void printWelcome() {
        cout << "Welcome to the Adventure Game!\n";
        cout << "Type 'help' if you need help.\n";
        cout << currentRoom->getLongDescription();
    }

    // Main game loop
    void play() {
        printWelcome();
OAOAOA        while (true) {
            Command* command = parser->getCommand();
            if (processCommand(command)) break;
OAOAOA            delete command; // free memory for command
OAOAOA        }
    }
OAOAOA
    // Process a command
OAOAOA    bool processCommand(Command* command) {
        if (command->isUnknown()) {
OAOAOA            cout << "I don't know what you mean...\n";
            return false;
        }

        const char* word = command->getCommandWord();

        if (strcmp(word, "help") == 0) printHelp();
        else if (strcmp(word, "go") == 0) goRoom(command);
        else if (strcmp(word, "take") == 0) takeItem(command);
        else if (strcmp(word, "drop") == 0) dropItem(command);
        else if (strcmp(word, "inventory") == 0) showInventory();
        else if (strcmp(word, "quit") == 0) return quitGame(command);

        return false;
    }

    // Move to another room
    void goRoom(Command* command) {
        if (!command->hasSecondWord()) {
            cout << "Go where?\n";
            return;
        }

        const char* direction = command->getSecondWord();
        Room* nextRoom = currentRoom->getExit(direction);

        if (nextRoom == nullptr) cout << "There is no exit in that direction!\n";
        else {
            currentRoom = nextRoom;
            cout << currentRoom->getLongDescription();
        }
    }

    // Take an item
    void takeItem(Command* command) {
        if (!command->hasSecondWord()) {
            cout << "Take what?\n";
            return;
        }

        const char* itemName = command->getSecondWord();
        Item* itemToTake = nullptr;

        for (Item* it : currentRoom->items) {
            if (strcasecmp(it->getName(), itemName) == 0) {
                itemToTake = it;
                break;
            }
        }

        if (itemToTake) {
            inventory.push_back(itemToTake);
            currentRoom->removeItem(itemToTake);
            itemsCollected++;
            cout << "You have taken the " << itemToTake->getName() << ".\n";
            cout << "You have collected " << itemsCollected << " item(s).\n";
        } else {
            cout << "There is no " << itemName << " here.\n";
        }
    }

    // Drop an item
    void dropItem(Command* command) {
        if (!command->hasSecondWord()) {
            cout << "Drop what?\n";
            return;
        }

        const char* itemName = command->getSecondWord();
        Item* itemToDrop = nullptr;

        for (Item* it : inventory) {
            if (strcasecmp(it->getName(), itemName) == 0) {
                itemToDrop = it;
                break;
            }
        }

        if (itemToDrop) {
            inventory.erase(remove(inventory.begin(), inventory.end(), itemToDrop), inventory.end());
            currentRoom->addItem(itemToDrop);
            cout << "You have dropped the " << itemToDrop->getName() << ".\n";
        } else {
            cout << "You don't have a " << itemName << ".\n";
        }
    }

    // Show inventory
    void showInventory() {
        if (inventory.empty()) cout << "Your inventory is empty.\n";
        else {
            cout << "You are carrying:\n";
            for (Item* it : inventory) cout << "- " << it->getName() << "\n";
        }
    }

    // Quit game
    bool quitGame(Command* command) {
        if (command->hasSecondWord()) {
            cout << "Quit what?\n";
            return false;
        }

        cout << "Thanks for playing! Goodbye.\n";
        return true;
    }

    // Print help
    void printHelp() {
        cout << "Your command words are:\n";
        cout << "  go  take  drop  inventory  quit  help\n";
    }
};

int main() {
    Game game;
    game.play();
    return 0;
}
