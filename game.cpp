#include<iostream>
#include<vector>
#include<string>
using namespace std;

class Entity{
public:
    virtual void describe(){
        cout << "Unknown entity\n";
    }
};

class Item : public Entity{
private:
    string name;
public:
    Item(string n){
        name = n;
    }
    string getName(){
        return name;
    }
};

class Room : public Entity{
private:
    string name;
    string description;
    Room *north, *south, *east, *west;
    vector<Item*> items;
    bool locked;
    string keyName;

public:
    Room(string n, string d){
        name = n;
        description = d;
        north = south = east = west = NULL;
        locked = false;
    }

    void setNorth(Room *r){ north = r; }
    void setSouth(Room *r){ south = r; }
    void setEast(Room *r){ east = r; }
    void setWest(Room *r){ west = r; }

    Room* getNorth(){ return north; }
    Room* getSouth(){ return south; }
    Room* getEast(){ return east; }
    Room* getWest(){ return west; }

    void addItem(Item *item){
        items.push_back(item);
    }

    Item* takeItem(string itemName){
        for(int i = 0; i < items.size(); i++){
            if(items[i]->getName() == itemName){
                Item* temp = items[i];
                items.erase(items.begin() + i);
                return temp;
            }
        }
        return NULL;
    }

    void setLock(string key){
        locked = true;
        keyName = key;
    }

    bool isLocked(){
        return locked;
    }

    string getKey(){
        return keyName;
    }

    void unlock(){
        locked = false;
    }

    void describe() override {
        cout << "\n-----------------------------\n";
        cout << name << endl;
        cout << description << endl;

        cout << "\nItems: ";
        if(items.empty()) cout << "None";
        else{
            for(auto item : items)
                cout << item->getName() << " ";
        }
        cout << endl;

        cout << "Exits: ";
        if(north) cout << "north ";
        if(south) cout << "south ";
        if(east) cout << "east ";
        if(west) cout << "west ";
        cout << endl;
        cout << "-----------------------------\n";
    }
};

class Character : public Entity{
protected:
    Room *currentRoom;

public:
    void setRoom(Room *r){
        currentRoom = r;
    }

    Room* getRoom(){
        return currentRoom;
    }

    virtual void move(string direction){
        cout << "Character moves\n";
    }
};

class Player : public Character{
private:
    vector<Item*> inventory;

public:
    bool hasItem(string name){
        for(auto item : inventory){
            if(item->getName() == name)
                return true;
        }
        return false;
    }

    void move(string direction) override {
        Room* next = NULL;

        if(direction == "north") next = currentRoom->getNorth();
        else if(direction == "south") next = currentRoom->getSouth();
        else if(direction == "east") next = currentRoom->getEast();
        else if(direction == "west") next = currentRoom->getWest();

        if(next == NULL){
            cout << "You can't go that way\n";
            return;
        }

        if(next->isLocked()){
            if(hasItem(next->getKey())){
                cout << "You used " << next->getKey() << " to unlock the path\n";
                next->unlock();
            } else {
                cout << "The path is locked. You need " << next->getKey() << endl;
                return;
            }
        }

        currentRoom = next;
        cout << "You move " << direction << endl;
    }

    void pickItem(string itemName){
        Item* item = currentRoom->takeItem(itemName);
        if(item != NULL){
            inventory.push_back(item);
            cout << "You picked up " << itemName << endl;
        } else {
            cout << "Item not found\n";
        }
    }

    void showInventory(){
        cout << "\nInventory: ";
        if(inventory.empty()) cout << "Empty";
        else{
            for(auto item : inventory)
                cout << item->getName() << " ";
        }
        cout << endl;
    }
};

int main(){

    Room* hall = new Room("Entrance Hall", "You stand at the entrance of an unknown place");
    Room* forest = new Room("Dark Forest", "Tall trees block the light");
    Room* library = new Room("Library", "Old books are scattered everywhere");
    Room* dungeon = new Room("Dungeon", "A heavy gate blocks the way forward");
    Room* treasure = new Room("Treasure Room", "A chest of gold lies before you");

    hall->setNorth(forest);
    forest->setSouth(hall);

    hall->setEast(library);
    library->setWest(hall);

    forest->setNorth(dungeon);
    dungeon->setSouth(forest);

    dungeon->setEast(treasure);
    treasure->setWest(dungeon);

    forest->addItem(new Item("torch"));
    library->addItem(new Item("key"));

    dungeon->setLock("key");

    Player player;
    player.setRoom(hall);

    string command, arg;

    cout << "Adventure Game Started\n";
    cout << "Commands: move <direction>, take <item>, inventory, exit\n";

    while(true){
        player.getRoom()->describe();

        if(player.getRoom() == treasure){
            cout << "You found the treasure. You win\n";
            break;
        }

        cout << "\nEnter command: ";
        cin >> command;

        if(command == "move"){
            cin >> arg;
            player.move(arg);
        }
        else if(command == "take"){
            cin >> arg;
            player.pickItem(arg);
        }
        else if(command == "inventory"){
            player.showInventory();
        }
        else if(command == "exit"){
            break;
        }
        else{
            cout << "Invalid command\n";
        }
    }

    return 0;
}