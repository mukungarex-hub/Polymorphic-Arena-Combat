#include <iostream>
#include <string>

using namespace std;

class Character;

class Item {
protected:
    string itemName;

public:
    Item(string name) : itemName(name) {}
    virtual ~Item() {}

    string getName() const { return itemName; }

    virtual void use(Character& user) = 0;
};

class HealthPotion : public Item {
private:
    int healAmount;

public:
    HealthPotion() : Item("Health Potion"), healAmount(40) {}

    void use(Character& user) override;
};


class Inventory {
private:
    Item* slots[2];
    int itemCount;

public:
    Inventory() : itemCount(0) {
        slots[0] = nullptr;
        slots[1] = nullptr;
    }

    ~Inventory() {
        for (int i = 0; i < 2; i++) {
            if (slots[i] != nullptr) delete slots[i];
        }
    }

    bool addItem(Item* newItem) {
        if (itemCount < 2) {
            slots[itemCount] = newItem;
            itemCount++;
            return true;
        }
        return false;
    }

    Item* getAvailableItem() {
        if (itemCount > 0) {
            Item* itemToUse = slots[itemCount - 1];
            slots[itemCount - 1] = nullptr;
            itemCount--;
            return itemToUse;
        }
        return nullptr;
    }

    bool hasItems() const { return itemCount > 0; }
};


class Character {
protected:
    string name;
    int health;
    int maxHealth;
    int baseAttackPower;
    Inventory inventory;

public:
    Character(string charName, int hp, int attack)
        : name(charName), maxHealth(hp), health(hp), baseAttackPower(attack) {}

    virtual ~Character() {}

    string getName() const { return name; }
    int getHealth() const { return health; }
    bool isAlive() const { return health > 0; }

    void heal(int amount) {
        health += amount;
        if (health > maxHealth) health = maxHealth;
        cout << "[HEAL] " << name << " recovers " << amount << " Health Points. (Current Health: " << health << "/" << maxHealth << ")\n";
    }

    void takeDamage(int damage) {
        if (damage < 0) damage = 0;
        health -= damage;
        if (health < 0) health = 0;
        cout << "[DAMAGE] " << name << " takes " << damage << " damage. (Current Health: " << health << "/" << maxHealth << ")\n";
    }

    void giveItem(Item* item) {
        if (!inventory.addItem(item)) {
            delete item;
        }
    }

    void checkAndUseItems() {
        if (health < (maxHealth * 0.4) && inventory.hasItems()) {
            Item* dynamicItem = inventory.getAvailableItem();
            if (dynamicItem != nullptr) {
                cout << "\n[INVENTORY] " << name << " checks their inventory bag...";
                dynamicItem->use(*this);
                delete dynamicItem;
            }
        }
    }

    virtual void attack(Character& target) = 0;
};


void HealthPotion::use(Character& user) {
    cout << " [ITEM] Consumed " << itemName << ".\n";
    user.heal(healAmount);
}


class warrior : public Character {
private:
    int rage;

public:
    warrior(string name, int hp, int attack) : Character(name, hp, attack), rage(0) {}

    void attack(Character& target) override {
        cout << "\n[TURN] " << name << " the warrior swings a massive greataxe.\n";
        int finalDamage = baseAttackPower;

        if (rage >= 50) {
            finalDamage *= 2;
            rage -= 50;
            cout << "[CRITICAL STRIKE] " << name << " consumes fifty Rage points for a devastating blow.\n";
        } else {
            rage += 25;
            cout << "[RESOURCE] " << name << " gains twenty-five Rage points. (Current Rage: " << rage << "/100)\n";
        }
        target.takeDamage(finalDamage);
    }
};


class mage : public Character {
private:
    int mana;

public:
    mage(string name, int hp, int attack, int initialMana)
        : Character(name, hp, attack), mana(initialMana) {}

    void attack(Character& target) override {
        cout << "\n[TURN] " << name << " the mage channels a spell from their glowing staff.\n";

        if (mana >= 30) {
            int spellDamage = baseAttackPower + 25;
            mana -= 30;
            cout << "[SPELLCAST] " << name << " casts Arcane Blast. (Mana remaining: " << mana << ")\n";
            target.takeDamage(spellDamage);
        } else {
            int basicDamage = baseAttackPower / 2;
            cout << "[LOW MANA] " << name << " hits the target with a minor staff strike.\n";
            target.takeDamage(basicDamage);
            mana += 20;
        }
    }
};


class assassin : public Character {
private:
    int energy;
    int comboPoints;

public:
    assassin(string name, int hp, int attack)
        : Character(name, hp, attack), energy(100), comboPoints(0) {}

    void attack(Character& target) override {
        cout << "\n[TURN] " << name << " the assassin strikes swiftly from the shadows.\n";

        if (comboPoints >= 3 && energy >= 40) {
            int executionDamage = baseAttackPower + (comboPoints * 15);
            energy -= 40;
            cout << "[EXECUTION] " << name << " consumes " << comboPoints << " Combo Points for an Eviscerate strike.\n";
            comboPoints = 0;
            target.takeDamage(executionDamage);
        } else if (energy >= 30) {
            energy -= 30;
            comboPoints++;
            cout << "[COMBO] " << name << " lands a quick strike and gains one Combo Point. (Current Combo Points: " << comboPoints << "/5)\n";
            target.takeDamage(baseAttackPower);
        } else {
            cout << "[EXHAUSTED] " << name << " rests for a moment to regain energy resources.\n";
            energy += 40;
        }
    }
};


int main() {
    cout << "=========================================\n";
    cout << "          THREE-WAY COMBAT ARENA          \n";
    cout << "=========================================\n\n";

    Character* arenaFighters[3];
    arenaFighters[0] = new warrior("scorpion", 160, 14);
    arenaFighters[1] = new mage("drax", 95, 10, 80);
    arenaFighters[2] = new assassin("deadpool", 115, 16);

    for (int i = 0; i < 3; i++) {
        arenaFighters[i]->giveItem(new HealthPotion());
    }

    int round = 1;
    int activeFighters = 3;

    while (activeFighters > 1) {
        cout << "\n=============================================";
        cout << "\n BATTLE ROUND " << round << " BEGINS";
        cout << "\n===========================================\n";

        for (int i = 0; i < 3; i++) {
            if (!arenaFighters[i]->isAlive()) continue;

            arenaFighters[i]->checkAndUseItems();

            int targetIndex = (i + 1) % 3;
            while (!arenaFighters[targetIndex]->isAlive() && targetIndex != i) {
                targetIndex = (targetIndex + 1) % 3;
            }

            if (targetIndex != i) {
                arenaFighters[i]->attack(*arenaFighters[targetIndex]);
            }
        }

        activeFighters = 0;
        for (int i = 0; i < 3; i++) {
            if (arenaFighters[i]->isAlive()) activeFighters++;
        }

        round++;
        if (round > 15) break;
    }

    cout << "\n=============================================\n";
    cout << "               ARENA RESULTS                 \n";
    cout << "==========================================\n";

    Character* winner = nullptr;
    for (int i = 0; i < 3; i++) {
        if (arenaFighters[i]->isAlive()) {
            winner = arenaFighters[i];
        }
    }

    if (winner != nullptr) {
        cout << "RESULT: The champion of the arena is " << winner->getName() << ".\n";
    } else {
        cout << "RESULT: No combatants survived the match.\n";
    }

    for (int i = 0; i < 3; i++) {
        delete arenaFighters[i];
    }

    return 0;
}
