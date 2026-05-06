#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

enum class HeroClass { Warrior, Mage, Ranger };
enum class EnemyType { Goblin, Skeleton, Troll };

class Hero;
class Enemy;

int  rollDice(int sides);
int  calcDamage(int baseAttack);
void runFight(Hero &hero, Enemy &enemy);
void printDivider();





class Hero {
private:
    int hp;
    int maxHP;

public:
    string    name;
    HeroClass heroClass;
    int       attack;
    int       level;
    int       wins;

    Hero(string n, HeroClass cls);

    int getHP();

    int getMaxHP();

    void takeDamage(int dmg);

    void heal(int amount);

    void levelUp();

    bool isAlive();

    string className();

    void print();
};

class Enemy {
private:
    int hp;
    int maxHP;

public:
    string    name;
    EnemyType type;
    int       attack;

    Enemy(string n, EnemyType t);

    int getHP();
    int getMaxHP();
    void takeDamage(int dmg);
    bool isAlive();
    string typeName();
    void print();
};

void runFight(Hero &hero, Enemy &enemy) {
    cout << "\n--- " << hero.name << " vs " << enemy.name << " ---" << endl;

    int round = 1;
    while (hero.isAlive() && enemy.isAlive()) {
        int heroDmg  = calcDamage(hero.attack);
        int enemyDmg = calcDamage(enemy.attack);

        enemy.takeDamage(heroDmg);
        hero.takeDamage(enemyDmg);

        cout << "Round " << round << ":  "
             << hero.name  << " deals " << heroDmg  << " → " << enemy.name << " HP " << enemy.getHP() << "  |  "
             << enemy.name << " deals " << enemyDmg << " → " << hero.name  << " HP " << hero.getHP()  << endl;

        round++;
    }

    printDivider();
    if (hero.isAlive()) {
        cout << hero.name << " defeated " << enemy.name << ", as expected" << endl;
        hero.wins++;
        hero.levelUp();
    } else {
        cout << hero.name << " is defeated by " << enemy.name << "." << endl;
    }
}

int main() {
    srand(time(0));

    vector<Hero> guild;
    guild.push_back(Hero("Eric",  HeroClass::Mage));
    guild.push_back(Hero("Kevin",  HeroClass::Warrior));
    guild.push_back(Hero("David", HeroClass::Ranger));

    vector<Enemy> dungeon;
    dungeon.push_back(Enemy("EvilEric",    EnemyType::Goblin));
    dungeon.push_back(Enemy("EvilKevin", EnemyType::Skeleton));
    dungeon.push_back(Enemy("EvilDavid",    EnemyType::Troll));

    cout << "=== Guild ===" << endl;
    for (Hero &h : guild)    h.print();

    cout << "\n=== Dungeon ===" << endl;
    for (Enemy &e : dungeon) e.print();

    cout << "\n========== GUILD WARS BEGINS ==========" << endl;

    cout << "\n=== Guild ===" << endl;
    for (Hero &h : guild) h.print();

    cout << "\n=== Dungeon ===" << endl;
    for (Enemy &e : dungeon) e.print();
    printDivider();

    int dungeonCleared = 0;

    for (int e = 0; e < (int)dungeon.size(); e++) {
        cout << "\n*** New Foe: ";
        dungeon[e].print();

        bool enemyDefeated = false;

        for (int h = 0; h < (int)guild.size(); h++) {
            if (!guild[h].isAlive()) {
                cout << guild[h].name << " Skipping " << endl;
                continue;
            }

            runFight(guild[h], dungeon[e]);

            if (!dungeon[e].isAlive()) {
                enemyDefeated = true;
                dungeonCleared++;
                break;
            }
        }

        if (!enemyDefeated) {
            cout << "EVERYONE LOST TO " << dungeon[e].name << "HOWWW BRO?!?" << endl;
            break;
        }
    }

    cout << "\n========== GUILD WARS OVER ==========" << endl;
    cout << "\nFinal Guild Status:" << endl;
    for (Hero &h : guild) h.print();

    cout << "\nDungeon rooms cleared: " << dungeonCleared << " / " << dungeon.size() << endl;

    if (dungeonCleared == (int)dungeon.size())
        cout << "THE GUILD SOMEHOW BEAT THE DUNGEON!!?!?" << endl;
    else
        cout << "THE GUILD IS LOWK TRASH, AND FAILED." << endl;

    return 0;
}

int rollDice(int sides)        { return rand() % sides + 1; }
int calcDamage(int baseAttack) { return rollDice(6) + baseAttack; }
void printDivider()            { cout << "----------------------------------------" << endl; }


Hero::Hero(string n, HeroClass cls) {
    name      = n;
    heroClass = cls;
    level     = 1;
    wins      = 0;

    if      (cls == HeroClass::Warrior) { maxHP = 110; attack = 18; }
    else if (cls == HeroClass::Mage)    { maxHP = 80;  attack = 14; }
    else                                { maxHP = 90;  attack = 12; }

    hp = maxHP;
}

Enemy::Enemy(string n, EnemyType t) {
    name = n;
    type = t;

    if      (t == EnemyType::Goblin)   { maxHP = 45;  attack = 7;  }
    else if (t == EnemyType::Skeleton) { maxHP = 60;  attack = 10; }
    else                               { maxHP = 90;  attack = 14; }

    hp = maxHP;
}

int Hero::getHP() {
    return hp;
}

int Hero::getMaxHP() {
    return maxHP;
}

void Hero::takeDamage(int dmg) {
    hp -= dmg;
    if (hp < 0) hp = 0;
}

void Hero::heal(int amount) {
    hp += amount;
    if (hp > maxHP) {
        hp = maxHP;
    }
}

void Hero::levelUp() {
    level += 10;
    attack += 2;
    maxHP += 10;
    hp = maxHP;
    cout << name << " Congratz. U leveled up. Current level: " << level << endl;
}

bool Hero::isAlive() {
    return hp > 0;
}

string Hero::className() {
    if (heroClass == HeroClass::Warrior) {
        return "Warrior";
    }
    if (heroClass == HeroClass::Mage) {
        return "Mage";
    }
    if (heroClass == HeroClass::Ranger) {
        return "Ranger";
    }
    return "Unknown";
}

void Hero::print() {
    cout << "[" << name << " | " << className() << "]  HP: " << hp << "/" << maxHP
         << "  ATK: " << attack << "  LVL: " << level << "  Wins: " << wins << endl;
}

int Enemy::getHP() {
    return hp;
}

int Enemy::getMaxHP() {
    return maxHP;
}

void Enemy::takeDamage(int dmg) {
    hp -= dmg;
    if (hp < 0) hp = 0;
}

bool Enemy::isAlive() {
    return hp > 0;
}

string Enemy::typeName() {
    if (type == EnemyType::Goblin) {
        return "Goblin";
    }
    if (type == EnemyType::Skeleton) {
        return "Skeleton";
    }
    if (type == EnemyType::Troll) {
        return "Troll";
    }
    return "Unknown";
}

void Enemy::print() {
    cout << "{" << name << " | " << typeName() << "}  HP: " << hp << "/" << maxHP
         << "  ATK: " << attack << endl;
}