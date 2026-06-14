#include "eniesLobby.h"

/*
 * BattleContext
 */
BattleContext::BattleContext() {
    turnCount = 0;
    morale = 0;
    alarmLevel = 0;
    rescueProgress = 0;
    escapeProgress = 0;
    busterCallTimer = 0;
    mainGateDestroyed = false;
    robinRescued = false;
    bridgeOpened = false;
    battleEnded = false;
    resultCode = "";
}

void BattleContext::nextTurn() {
    // TODO: implement
    turnCount += 1;
}

/*
 * Character
 */
Character::Character() {
    name = "";
    hp = 0;
    maxHp = 0;
    atk = 0;
    def = 0;
    speed = 0;
    energy = 0;
    alive = false;
    hasDefeatedEnemy  = false;
    hasAttacked = false;
    isLowestHpTarget = false;
}

Character::Character(string name, int hp, int atk, int def, int speed, int energy) {
    this->name = name;
    this->hp = hp;
    maxHp = hp;
    this->atk = atk;
    this->def = def;
    this->speed = speed;
    this->energy = energy;
    alive = hp > 0; 
    hasDefeatedEnemy = false;
    hasAttacked = false;
    isLowestHpTarget = false;
}

Character::~Character() {
    // TODO: implement if needed
}

int Character::attack(Building* target, BattleContext& context) {
    return 0;
}

int Character::specialSkill(Building* target, BattleContext& context) {
    return 0;
}

void Character::endTurn(BattleContext& context) {
    return ;
}

bool Character::useEnergy(int amount) {
    if (this->energy < amount) {
        return false; 
    }
    this->energy -= amount;
    if (this->energy < 0) this->energy = 0; 
    return true; 
}

void Character::receiveDamage(int damage) {
    int real_damage = damage - def;
    if(real_damage > 0)
        hp -=  real_damage;
    if(hp <= 0){
        hp = 0;
        alive = false;
    }
}

bool Character::isAlive() const {
    // TODO: implement
    return alive;
}

string Character::getName() const {
    // TODO: implement
    return name;
}

int Character::getHP() const {
    // TODO: implement
    return hp;
}

int Character::getSpeed() const {
    // TODO: implement
    return speed;
}

int Character::getDef() const {
    // TODO: implement
    return def;
}  

int Character::getmaxHp() const {
    // TODO: implement
    return maxHp;
}

int Character::getEnergy() const {
    // TODO: implement
    return energy;
}

bool Character::isStrawHat() const {
    return false;
}

bool Character::isCP9() const {
    return false;
}

void Character::setSpeed(int newspeed){
    if(newspeed < 0)
        speed = 0;
    else
        speed = newspeed;
} 

void Character::setDef(int newdef){
    if(newdef < 0)
        def = 0;
    else 
        def = newdef;
}

void Character::setHp(int newHp){
    if (newHp > maxHp) {
        hp = maxHp;
    } else if (newHp <= 0) {
        hp = 0;
        alive = false; 
    } else {
        hp = newHp;
    }
}

void Character::setLowestHpFlag(bool flag){ 
    isLowestHpTarget = flag; 
}

bool Character::getLowestHpFlag() const{ 
    return isLowestHpTarget; 
}

int Character::calcActualDamage(int rawDamage, Character* target) const {
    return rawDamage - target->getDef() < 0 ? 0 : rawDamage - target->getDef();
}
/*
 * StrawHat
 */
StrawHat::StrawHat() : Character() {
    bounty = 0;
}

StrawHat::StrawHat(string name, int hp, int atk, int def,
                   int speed, int energy, long long bounty): Character(name, hp, atk, def, speed, energy)
{
    this->bounty = bounty;
}

bool StrawHat::isStrawHat() const {
    // TODO: implement
    return true;
}

string StrawHat::str() const {
    // TODO: implement
    stringstream ss;
    ss << "StrawHat[name=" << name 
       << ", hp=" << hp 
       << ", atk=" << atk 
       << ", def=" << def 
       << ", speed=" << speed 
       << ", energy=" << energy 
       << ", bounty=" << bounty << "]";
       
    return ss.str();
}

/*
 * Luffy
 */
Luffy::Luffy(string name, int hp, int atk, int def,
             int speed, int energy, long long bounty): StrawHat(name, hp, atk, def, speed, energy, bounty) { 
    // TODO: implement
}

int Luffy::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage;
    double HP_percent = hp*1.0/maxHp;
    if(HP_percent > 0.5)
        damage = atk;
    else if(HP_percent > 0.3)
        damage = ceil(atk*1.15);
    else
        damage = ceil(atk*1.3);

    bool was_alive = target->isAlive();

    target->receiveDamage(damage);

    if (was_alive && !target->isAlive()){
        context.morale += 5;
        if (context.morale > 100) context.morale = 100;
        hasDefeatedEnemy = true;
    }
    return calcActualDamage(damage, target);
}

int Luffy::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if (hp < 0.15 * maxHp || !useEnergy(20))
        return 0;
    int damage = 2 * atk;
    speed += 15;
    atk += 15;
    context.alarmLevel += 10;
    if (context.alarmLevel > 100) context.alarmLevel = 100;
    hp -= ceil(0.08 * maxHp);
    
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);

    if (was_alive && !target->isAlive()){
        hasDefeatedEnemy = true;
    }
    return calcActualDamage(damage, target);
}

int Luffy::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage;
    double HP_percent = hp*1.0/maxHp;
    if(HP_percent > 0.5)
        damage = atk;
    else if(HP_percent > 0.3)
        damage = ceil(atk*1.15);
    else
        damage = ceil(atk*1.3);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }

    return damage;
}

int Luffy::specialSkill(Building* target, BattleContext& context) {
    // TODO: implement
    if (hp < 0.15 * maxHp || !useEnergy(20))
        return 0;
    int damage = 2 * atk;
    speed += 15;
    atk += 15;
    hp -= ceil(0.08 * maxHp);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    context.alarmLevel += 10;
    if (context.alarmLevel > 100) context.alarmLevel = 100;

    return damage;

}

void Luffy::endTurn(BattleContext& context) {
    // TODO: implement
    if (hp <= 0.3 * maxHp){
        context.morale += 3;
        if (context.morale > 100) context.morale = 100;
    }
    if (hasDefeatedEnemy){
        energy += 5;
        if (energy > 100) energy = 100;
        hasDefeatedEnemy = false;
    }
}

/*
 * Zoro
 */
Zoro::Zoro(string name, int hp, int atk, int def,
           int speed, int energy, long long bounty): StrawHat(name, hp, atk, def, speed, energy, bounty) {
    // TODO: implement
}

int Zoro::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.2* def);

    if(target->getHP()*1.0/target->getmaxHp() < 0.4)
        damage = ceil(damage * 1.15);

    bool was_alive = target->isAlive();
    target->receiveDamage(damage);

    if (was_alive && !target->isAlive()){
        hasDefeatedEnemy = true;
    }
    return calcActualDamage(damage, target);
}
int Zoro::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(15)) 
        return 0;
    int damage = ceil(2.2 * atk);
    if(target->getHP()*1.0/target->getmaxHp() < 0.5)
        damage = ceil(damage * 1.5);
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);

    if (was_alive && !target->isAlive()){
        energy += 8;
        if(energy > 100) energy = 100;
        context.morale += 4;
        if(context.morale > 100) context.morale = 100; 
        hasDefeatedEnemy = true;
    }
    return calcActualDamage(damage, target);
}

int Zoro::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.2* def);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

int Zoro::specialSkill(Building* target, BattleContext& context) {
    // TODO: implement
     if (!useEnergy(15)) 
        return 0;
    int damage = ceil(2.2 * atk);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

void Zoro::endTurn(BattleContext& context) {
    // TODO: implement
    if(hasDefeatedEnemy){
        atk = ceil(1.05 * atk);
        context.morale += 6;
        if(context.morale > 100) context.morale = 100; 
        hasDefeatedEnemy = false;
    }
}

/*
 * Sanji
 */
Sanji::Sanji(string name, int hp, int atk, int def,
             int speed, int energy, long long bounty) : StrawHat(name, hp, atk, def, speed, energy, bounty) {
    // TODO: implement
}

int Sanji::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.5 * speed);
    if(def > target->getDef())
        damage = ceil(damage * 1.1);
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);

    if (was_alive && !target->isAlive()){
        hasDefeatedEnemy = true;
    }
    return calcActualDamage(damage, target);
}

int Sanji::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(18)) 
        return 0;
    int damage = ceil(2.1 * atk);
    int actualDamage = calcActualDamage(damage, target);
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if(target->getName() == "Jabra")
        target->setDef(target->getDef()-12);
    else
        target->setDef(target->getDef()-8);
    
    if (was_alive && !target->isAlive()){
        hasDefeatedEnemy = true;
    }
    return actualDamage;
}

int Sanji::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.5 * speed);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

int Sanji::specialSkill(Building* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(18)) 
        return 0;
    int damage = ceil(2.1 * atk);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

void Sanji::endTurn(BattleContext& context) {
    // TODO: implement
    if(hasDefeatedEnemy){
        atk = ceil(1.1 * atk);
        context.morale += 8;
        if(context.morale > 100) context.morale = 100; 
        hasDefeatedEnemy = false;
    }
}

/*
 * Nami
 */
Nami::Nami(string name, int hp, int atk, int def,
           int speed, int energy, long long bounty) : StrawHat(name, hp, atk, def, speed, energy, bounty) {
    // TODO: implement
}

int Nami::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int originalDef = target->getDef();
    target->setDef(ceil(0.7 * originalDef));
    int damage = atk; 
    bool was_alive = target->isAlive();
    int actualDamage = calcActualDamage(damage, target);

    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        hasDefeatedEnemy = true;
        context.morale += 5;
        if(context.morale > 100) context.morale = 100;
    }
    target->setDef(originalDef);
    return actualDamage;
}
int Nami::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(20)) 
        return 0;
    int damage = atk + 40;
    target->setSpeed(target->getSpeed()-10);
    context.busterCallTimer += 1;
    context.alarmLevel -= 5;
    if(context.alarmLevel < 0) 
        context.alarmLevel = 0;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        hasDefeatedEnemy = true;
        context.morale += 5;
        if(context.morale > 100) context.morale = 100;
    }
    return calcActualDamage(damage, target);
    
}

int Nami::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(0.5 * atk);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

int Nami::specialSkill(Building* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(20)) 
        return 0;
    int damage = atk + 40;
    damage = ceil(1.5 * damage);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    context.busterCallTimer += 1;
    context.alarmLevel -= 5;
    if(context.alarmLevel < 0) 
        context.alarmLevel = 0;
    return damage;
}

void Nami::endTurn(BattleContext& context) {
    // TODO: implement
    if(hasDefeatedEnemy){
        energy += 6;
        if(energy > 100)
            energy = 100;
        hasDefeatedEnemy = false;
    }
}

/*
 * Chopper
 */
Chopper::Chopper(string name, int hp, int atk, int def,
                 int speed, int energy, long long bounty)  : StrawHat(name, hp, atk, def, speed, energy, bounty) {
    // TODO: implement
}

int Chopper::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    target->receiveDamage(damage);
    return calcActualDamage(damage, target);
}

int Chopper::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(15)) 
        return 0;
    target->setHp(ceil(target->getHP() + 35 + 0.5 * atk));
    
    if(target->getName() == "Luffy"){
        context.morale += 5;
        if(context.morale > 100) context.morale = 100;
    }
    return 0;

}

int Chopper::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

void Chopper::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Usopp
 */
Usopp::Usopp(string name, int hp, int atk, int def,
             int speed, int energy, long long bounty) : StrawHat(name, hp, atk, def, speed, energy, bounty) {
    // TODO: implement
}

int Usopp::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    if(target->getSpeed() < 50)
        damage = ceil(1.2 * damage);
    target->receiveDamage(damage);
    hasAttacked = true;
    return calcActualDamage(damage, target);
}

int Usopp::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(16)) 
        return 0;
    int damage = ceil(0.8 * atk);
    target->receiveDamage(damage);
    target->setSpeed(target->getSpeed()-12);
    context.escapeProgress += 8;
    if(context.escapeProgress > 100)
        context.escapeProgress = 100;
    hasAttacked = true;
    return calcActualDamage(damage, target);
}

int Usopp::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(0.5 * atk);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    hasAttacked = true;
    return damage;
}

int Usopp::specialSkill(Building* target, BattleContext& context) {
    // TODO: implement
    if (!useEnergy(16)) 
        return 0;
    int damage = ceil(0.8 * atk);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }

    context.escapeProgress += 8;
    if(context.escapeProgress > 100)
        context.escapeProgress = 100;
    hasAttacked = true;
    
    return damage;
}

void Usopp::endTurn(BattleContext& context) {
    // TODO: implement
    if(hasAttacked){
    context.morale += 10;
    if(context.morale > 100) context.morale = 100;
    hasAttacked = false;
    }
}

/*
 * Franky
 */
Franky::Franky(string name, int hp, int atk, int def,
               int speed, int energy, long long bounty) : StrawHat(name, hp, atk, def, speed, energy, bounty)  {
    // TODO: implement
}

int Franky::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.3 * def);
    if(target->isCP9())
        damage = ceil(1.1 * damage);
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale += 5;
        if(context.morale > 100) context.morale = 100;
    }
    return calcActualDamage(damage, target);
}

int Franky::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = 0;
    bool was_alive = target->isAlive();
    if(useEnergy(30)){
        damage = ceil(1.2 * atk);
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale += 5;
        if(context.morale > 100) context.morale = 100;
        }
    }
    else if(useEnergy(20)){
        damage = ceil(1.8 * atk);
        if(target->getName() == "Lucci")
            damage = ceil(1.2 * damage);
        target->receiveDamage(damage);
        target->setSpeed(target->getSpeed()-8);
        if (was_alive && !target->isAlive()){
            context.morale += 5;
            if(context.morale > 100) context.morale = 100;
        }
    }
    return calcActualDamage(damage, target);
}

int Franky::attack(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.3 * def);
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

int Franky::specialSkill(Building* target, BattleContext& context) {
    // TODO: implement
    int damage = 0;
    if(useEnergy(30)){
        damage = target->getHP(); 
    }
    else if(useEnergy(20)){
        damage = ceil(1.8 * atk);
    }
    bool was_destroyed = target->isDestroyed();
    target->receiveDamage(damage);
    if (!was_destroyed && target->isDestroyed()) {
        target->onDestroyed(context);
    }
    return damage;
}

void Franky::endTurn(BattleContext& context) {
    // TODO: implement
    if (hp > 0.7 * maxHp)
        def += 5;
    else if (hp < 0.3 * maxHp)
        atk = ceil(atk * 1.1);
}

/*
 * CP9Agent
 */
CP9Agent::CP9Agent() : Character() {
    doriki = 0;
}

CP9Agent::CP9Agent(string name, int hp, int atk, int def,
                   int speed, int energy, int doriki) : Character(name, hp, atk, def, speed, energy) {
    // TODO: implement
    this->doriki = doriki;
}

bool CP9Agent::isCP9() const {
    // TODO: implement
    return true;
}

string CP9Agent::str() const {
    // TODO: implement
    stringstream ss;
    ss << "CP9[name=" << name 
       << ", hp=" << hp 
       << ", atk=" << atk 
       << ", def=" << def 
       << ", speed=" << speed 
       << ", energy=" << energy 
       << ", doriki=" << doriki << "]";
    return ss.str();
}
    

/*
 * Lucci
 */
Lucci::Lucci(string name, int hp, int atk, int def,
             int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement
}

int Lucci::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = ceil(atk + 0.05 * doriki);
    if (target->getHP() < 0.5 * target->getmaxHp())
        damage = ceil(1.2 * damage);
    target->receiveDamage(damage);
    return calcActualDamage(damage, target);
}

int Lucci::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if(!useEnergy(25))
        return 0;
    int originalDef = target->getDef();
    target->setDef(ceil(0.5 * originalDef));
    int damage = ceil(2.8 * atk);
    bool was_alive = target->isAlive();
    int actualDamage = calcActualDamage(damage, target);
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 10;
        if(context.morale < 0) context.morale = 0;
    }
    
    target->setDef(originalDef);
    return actualDamage;
}

void Lucci::endTurn(BattleContext& context) {
    // TODO: implement
    if (hp < 0.4 * maxHp)
        atk = ceil(1.05 * atk);
}

/*
 * Kaku
 */
Kaku::Kaku(string name, int hp, int atk, int def,
           int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement
}

int Kaku::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 5;
        if(context.morale < 0) context.morale = 0;
        }
    return calcActualDamage(damage, target);
}

int Kaku::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    bool was_alive = target->isAlive();
    int totalActualDamage = 0;
    double damageMultiplier[3] = {1.2, 1, 0.8};
    if(!useEnergy(20))
        return 0;
    for(int i = 0; i < 3 && target->isAlive(); i++){
        int rawHit = ceil(atk * damageMultiplier[i]);
        int actualHit = calcActualDamage(rawHit, target);
        target->receiveDamage(rawHit);
        totalActualDamage += actualHit;

        if(was_alive && !target->isAlive()){
            context.morale -= 5;
            if(context.morale < 0) context.morale = 0;
        }
    }
    return totalActualDamage;
} 



void Kaku::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Jabra
 */
Jabra::Jabra(string name, int hp, int atk, int def,
             int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement
}

int Jabra::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    target->receiveDamage(damage);
    return calcActualDamage(damage, target);
}

int Jabra::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if(!useEnergy(18))
        return 0;
    int damage = ceil(1.5 * atk);
    if(hp < 0.3 * maxHp)
        damage = ceil(1.25 * damage);
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 5;
        if(context.morale < 0) context.morale = 0;
        } 
    return calcActualDamage(damage, target);
}

void Jabra::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Blueno
 */
Blueno::Blueno(string name, int hp, int atk, int def,
               int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement 
}

int Blueno::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 5;
        if(context.morale < 0) context.morale = 0;
        }
    return calcActualDamage(damage, target);
}

int Blueno::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if(!useEnergy(15))
        return 0;
    int damage = ceil(1.3 * atk);
    if(hp > 0.5 * maxHp)
        damage += 20;
    else
        damage += 40;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 5;
        if(context.morale < 0) context.morale = 0;
        } 
    return calcActualDamage(damage, target);
    }
void Blueno::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Kalifa
 */
Kalifa::Kalifa(string name, int hp, int atk, int def,
               int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement
}

int Kalifa::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    target->receiveDamage(damage);
    return calcActualDamage(damage, target);
}

int Kalifa::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if(!useEnergy(18))
        return 0;
    int damage = ceil(1.4 * atk);
    target->receiveDamage(damage);
    int lostMorale = (target->getName()=="Nami") ? 12 : 8;
    context.morale -= lostMorale;
    if(context.morale < 0) context.morale = 0;
    target->setSpeed(target->getSpeed()-6);
    return calcActualDamage(damage, target);
    }

void Kalifa::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Kumadori
 */
Kumadori::Kumadori(string name, int hp, int atk, int def,
                   int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement
}

int Kumadori::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 5;
        if(context.morale < 0) context.morale = 0;
        }
    return calcActualDamage(damage, target);
}

int Kumadori::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if(!useEnergy(16))
        return 0;
    int damage = ceil(30 + 0.1 * doriki);
    if(hp < 0.4 * maxHp)
        damage += 25;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if (was_alive && !target->isAlive()){
        context.morale -= 5;
        if(context.morale < 0) context.morale = 0;
        } 
    return calcActualDamage(damage, target);
    }

void Kumadori::endTurn(BattleContext& context) {
    // TODO: implement
}

/*
 * Fukurou
 */
Fukurou::Fukurou(string name, int hp, int atk, int def,
                 int speed, int energy, int doriki) : CP9Agent(name, hp, atk, def, speed, energy, doriki) {
    // TODO: implement
}

int Fukurou::attack(Character* target, BattleContext& context) {
    // TODO: implement
    int damage = atk;
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    return calcActualDamage(damage, target);
}

int Fukurou::specialSkill(Character* target, BattleContext& context) {
    // TODO: implement
    if(!useEnergy(14))
        return 0;
    int damage = ceil(1.3 * atk);
    if(target->getLowestHpFlag()) 
        damage += 20; 
    bool was_alive = target->isAlive();
    target->receiveDamage(damage);
    if(was_alive && !target->isAlive()){
        context.morale -= 6;
        if(context.morale < 0) context.morale = 0;
        } 
    return calcActualDamage(damage, target);
    }

void Fukurou::endTurn(BattleContext& context) {
    // TODO: implement
}

int Luffy::getSkillCost() const { return 20; }
int Zoro::getSkillCost() const { return 15; }
int Sanji::getSkillCost() const { return 18; }
int Nami::getSkillCost() const { return 20; }
int Chopper::getSkillCost() const { return 15; }
int Usopp::getSkillCost() const { return 16; }
int Franky::getSkillCost() const { return 20; } 
int Lucci::getSkillCost() const { return 25; }
int Kaku::getSkillCost() const { return 20; }
int Jabra::getSkillCost() const { return 18; }
int Blueno::getSkillCost() const { return 15; }
int Kalifa::getSkillCost() const { return 18; }
int Kumadori::getSkillCost() const { return 16; }
int Fukurou::getSkillCost() const { return 14; }

/*
 * Building
 */
Building::Building(string name, int hp) {
    // TODO: implement
    this->name = name;
    this->hp = hp;
    this->maxHP = hp;
    this->destroyed = hp <= 0;
}

Building::~Building() {
    // TODO: implement if needed
}

int Building::getHP() const{
    return hp;
}
string Building::getName() const{
    return name;
}

void Building::receiveDamage(int damage) {
    // TODO: implement
    if(damage > 0)
        hp -=  damage;
    if(hp <= 0){
        hp = 0;
        destroyed = true;
    }

}

bool Building::isDestroyed() const {
    // TODO: implement
    return destroyed;
}

void Building::onDestroyed(BattleContext& context) {

    return ;
}

string Building::str () const {
    // TODO: implement
    stringstream ss;
    ss << "Building [name=" << name 
       << ", hp=" << hp  
       << ", maxHP=" << maxHP 
       << ", destroyed=" << (destroyed ? "true" : "false") << "]";
    return ss.str();
}

/*
 * MainGate
 */
MainGate::MainGate(string name, int hp) : Building(name, hp) {}

void MainGate::applyEffect(BattleContext& context) {
    // TODO: implement
    
}

void MainGate::onDestroyed(BattleContext& context) {
    // TODO: implement
    if(destroyed){
    context.mainGateDestroyed = true;
    
    context.rescueProgress += 20;
    if(context.rescueProgress > 100)
        context.rescueProgress = 100;

    context.morale += 5;
    if(context.morale > 100)
        context.morale = 100;
    }
}

/*
 * Courthouse
 */
Courthouse::Courthouse(string name, int hp) : Building(name, hp) {}

void Courthouse::applyEffect(BattleContext& context) {
    // TODO: implement
    if(!destroyed){
        context.alarmLevel += 5;
        if(context.alarmLevel > 100)
        context.alarmLevel = 100;
    }
}

void Courthouse::onDestroyed(BattleContext& context) {
    // TODO: implement
    if(destroyed){
        context.alarmLevel -= 20;
        if(context.alarmLevel < 0)
        context.alarmLevel = 0;
    }

}

/*
 * TowerOfJustice
 */
TowerOfJustice::TowerOfJustice(string name, int hp) : Building(name, hp) {}

void TowerOfJustice::applyEffect(BattleContext& context) {
    // TODO: implement
    if(context.mainGateDestroyed && !context.robinRescued){
        context.rescueProgress += 5;
        if(context.rescueProgress > 100)
            context.rescueProgress = 100;
    }
    if(context.rescueProgress >= 100 && !context.robinRescued){
        context.robinRescued = true;
        context.morale += 10;
        if(context.morale > 100)
            context.morale = 100;
    }
}

/*
 * BridgeOfHesitation
 */
BridgeOfHesitation::BridgeOfHesitation(string name, int hp) : Building(name, hp) {}

void BridgeOfHesitation::applyEffect(BattleContext& context) {
    // TODO: implement
    if(!destroyed && context.robinRescued){
        context.bridgeOpened = true;
        context.escapeProgress += 5;
        if(context.escapeProgress > 100)
            context.escapeProgress = 100;
    }
    if(context.escapeProgress >= 100){
        context.battleEnded = true;
        context.resultCode = "STRAW_HAT_WIN";
    }
}

/*
 * BusterCallShip
 */
BusterCallShip::BusterCallShip(string name, int hp) : Building(name, hp) {}

void BusterCallShip::applyEffect(BattleContext& context) {
    // TODO: implement
    if(!destroyed){
        context.busterCallTimer -= 1;
        if (context.busterCallTimer < 0) context.busterCallTimer = 0;

    if(context.busterCallTimer <= 0) {
        context.battleEnded = true;
        context.resultCode = "BUSTER_CALL";
        }
    }
}

void BusterCallShip::onDestroyed(BattleContext& context) {
    // TODO: implement
    if(destroyed)
        context.busterCallTimer += 3;
}

/*
 * EniesLobbyBattle
 */
EniesLobbyBattle::EniesLobbyBattle(const string& filename) {
    // TODO: implement
    strawHats = new Character*[7];
    cp9Agents = new Character*[7];
    buildings = new Building*[5];

    strawHatCount = 0;
    cp9Count = 0;
    buildingCount = 0;
    loadFromFile(filename);
}

EniesLobbyBattle::~EniesLobbyBattle() {
    // TODO: implement
    for(int i = 0; i < strawHatCount; i++)
        delete *(strawHats + i);
    delete [] strawHats;

    for(int i = 0; i < cp9Count; i++)
        delete *(cp9Agents + i);
    delete [] cp9Agents;

    for(int i = 0; i < buildingCount; i++)
        delete *(buildings + i);
    delete [] buildings;

    TurnNode* current = turnOrder;
    TurnNode* nextNode = nullptr;
    while (current != nullptr) {
        nextNode = current->next; 
        delete current;           
        current = nextNode;       
    }
    turnOrder = nullptr;
}

void EniesLobbyBattle::loadFromFile(const string& filename) {
    // TODO: implement
    ifstream ifs;
    ifs.open(filename);
    string line;
    string name;
    int hp;
    int atk;
    int def;
    int speed;
    int energy;
    int bounty;
    int doriki;
    while( getline(ifs,line)){
        stringstream ss(line);
        string type;
        ss >> type;
        if(type == "CONTEXT"){
            ss >> context.morale 
            >> context.alarmLevel 
            >> context.rescueProgress 
            >> context.escapeProgress 
            >> context.busterCallTimer 
            >> maxTurns;
        }
        else if(type == "STRAW_HAT"){
            ss >> name >> hp >> atk >> def >> speed >> energy >> bounty;
            StrawHat* newMember = nullptr;
            if      (name == "Luffy")  newMember = new Luffy(name, hp, atk, def, speed, energy, bounty);
            else if (name == "Zoro")   newMember = new Zoro(name, hp, atk, def, speed, energy, bounty);
            else if (name == "Sanji")  newMember = new Sanji(name, hp, atk, def, speed, energy, bounty);
            else if (name == "Nami")   newMember = new Nami(name, hp, atk, def, speed, energy, bounty);
            else if (name == "Chopper")  newMember = new Chopper(name, hp, atk, def, speed, energy, bounty);
            else if (name == "Usopp")  newMember = new Usopp(name, hp, atk, def, speed, energy, bounty);
            else if (name == "Franky")  newMember = new Franky(name, hp, atk, def, speed, energy, bounty);
            if (newMember != nullptr) {
                addStrawHat(newMember);
            }
        }
        else if(type == "CP9"){ 
            ss >> name >> hp >> atk >> def >> speed >> energy >>  doriki;
            CP9Agent* newMember = nullptr;
            if      (name == "Lucci")  newMember = new Lucci(name, hp, atk, def, speed, energy,  doriki);
            else if (name == "Kaku")   newMember = new Kaku(name, hp, atk, def, speed, energy,  doriki);
            else if (name == "Jabra")  newMember = new Jabra(name, hp, atk, def, speed, energy,  doriki);
            else if (name == "Blueno")   newMember = new Blueno(name, hp, atk, def, speed, energy,  doriki);
            else if (name == "Kalifa")  newMember = new Kalifa(name, hp, atk, def, speed, energy,  doriki);
            else if (name == "Kumadori")  newMember = new Kumadori(name, hp, atk, def, speed, energy,  doriki);
            else if (name == "Fukurou")  newMember = new Fukurou(name, hp, atk, def, speed, energy,  doriki);
            if (newMember != nullptr) {
                addCP9Agent(newMember);
            }
        }
        else if(type == "BUILDING"){
            ss >> name >> hp;
            Building* newBuilding = nullptr;
            if      (name == "MainGate")  newBuilding = new MainGate(name, hp);
            else if (name == "Courthouse")  newBuilding = new Courthouse(name, hp);
            else if (name == "TowerOfJustice")  newBuilding = new TowerOfJustice(name, hp);
            else if (name == "BridgeOfHesitation")  newBuilding = new BridgeOfHesitation(name, hp);
            else if (name == "BusterCallShip")  newBuilding = new BusterCallShip(name, hp);
            if (newBuilding != nullptr) {
                addBuilding(newBuilding);
            }
        }
    }    
    ifs.close();
    buildTurnOrder();
}

void EniesLobbyBattle::addStrawHat(Character* character) {
    // TODO: implement
    *(strawHats + strawHatCount) = character;
    strawHatCount++;
}

void EniesLobbyBattle::addCP9Agent(Character* character) {
    // TODO: implement
    *(cp9Agents + cp9Count) = character;
    cp9Count++;
}

void EniesLobbyBattle::addBuilding(Building* building) {
    // TODO: implement
    *(buildings + buildingCount) = building;
    buildingCount++;
}

void EniesLobbyBattle::buildTurnOrder() {
    // TODO: implement
    TurnNode dummy{nullptr, nullptr};
    TurnNode* cur = &dummy;;

    for(int i = 0; i < strawHatCount; i++){
        TurnNode* newNode = new TurnNode{*(strawHats + i), nullptr};
        cur->next = newNode;
        cur = cur->next;
    }
    for(int i = 0; i < cp9Count; i++){
        TurnNode* newNode = new TurnNode{*(cp9Agents + i), nullptr};
        cur->next = newNode;
        cur = cur->next;
    }
    turnOrder = dummy.next;
}

void EniesLobbyBattle::runBattle() {
    // TODO: implement
    for (int i = 0; i < buildingCount; i++) {
        if (buildings[i]->isDestroyed()) {
            buildings[i]->onDestroyed(context);
        }
    }
    while(!context.battleEnded && context.turnCount != maxTurns){
        Character* Attacker = turnOrder->data;
        if(Attacker->isAlive())
            processTurn(Attacker);

        if (turnOrder != nullptr && turnOrder->next != nullptr) {
            TurnNode* cur = turnOrder;
            while(cur->next != nullptr){
                cur = cur->next;
            }
            cur->next = turnOrder;
            turnOrder = turnOrder->next;
            cur->next->next = nullptr;
        }

        processBuildings();
        context.nextTurn();
        checkEndCondition();

    }   
}


void EniesLobbyBattle::processTurn(Character* character){
    // TODO: implement
    Building* mainGatePtr = getBuilding(buildings, buildingCount, "MainGate");
    Building* CourthousePtr = getBuilding(buildings, buildingCount, "Courthouse");
    Building* BusterCallShipPtr =  getBuilding(buildings, buildingCount, "BusterCallShip");
    Building* BridgeOfHesitationPtr =  getBuilding(buildings, buildingCount, "BridgeOfHesitation");
    Building* targetBuilding = nullptr;
    Character* targetCharacter = nullptr;
    if(character->isStrawHat()){
        if(character->getName() == "Chopper" && character->getEnergy() >= 15)
            targetCharacter = findLowestHpStrawHat();
        else if(!mainGatePtr->isDestroyed() && mainGatePtr != nullptr)
            targetBuilding = mainGatePtr;
        else if(context.mainGateDestroyed && context.alarmLevel >= 50 && CourthousePtr != nullptr && !CourthousePtr->isDestroyed())
            targetBuilding = CourthousePtr;
        else if(context.busterCallTimer <= 5 && BusterCallShipPtr != nullptr && !BusterCallShipPtr->isDestroyed())
            targetBuilding = BusterCallShipPtr;
        else if(!context.robinRescued)
            targetCharacter = findFirstAliveCP9();
        else if(context.robinRescued){
            if(BridgeOfHesitationPtr != nullptr && !BridgeOfHesitationPtr->isDestroyed())
                targetBuilding = BridgeOfHesitationPtr;
            else    
                targetCharacter = findFirstAliveCP9();
        }
    }
    else if(character->isCP9()){
        targetCharacter = findFirstAliveStrawHat();
    }

    for (int i = 0; i < strawHatCount; i++) {
        strawHats[i]->setLowestHpFlag(false); 
    }
    
    Character* lowestStrawHat = findLowestHpStrawHat();
    if (lowestStrawHat != nullptr) {
        lowestStrawHat->setLowestHpFlag(true); 
    }

    if(targetCharacter != nullptr){
        if(character->getEnergy() >= character->getSkillCost())
            character->specialSkill(targetCharacter, context);
        else    
            character->attack(targetCharacter, context);
    }
    else if (targetBuilding != nullptr) {
        if(character->getEnergy() >= character->getSkillCost())
            character->specialSkill(targetBuilding, context);
        else
            character->attack(targetBuilding, context);
    }
    character->endTurn(context);
}

void EniesLobbyBattle::processBuildings() {
    // TODO: implement
    for (int i = 0; i < buildingCount; i++) {
        buildings[i]->applyEffect(context);
    }
}

void EniesLobbyBattle::checkEndCondition() {
    // TODO: implement
    if(context.robinRescued == true && context.escapeProgress >= 100){
        context.resultCode = "STRAW_HAT_WIN";
        context.battleEnded = true;
    }

    else if(context.busterCallTimer <= 0){
        context.resultCode = "BUSTER_CALL";
        context.battleEnded = true;
    }

    else if(isAllDefeated(strawHats, strawHatCount)){
        context.resultCode = "CP9_WIN";
        context.battleEnded = true;
    }

    else if (isAllDefeated(cp9Agents, cp9Count)) {
        context.battleEnded = true;
        context.resultCode = "STRAW_HAT_WIN_BY_DEFEAT_CP9";
    }

    else if (context.turnCount >= maxTurns) {
        context.battleEnded = true;
        context.resultCode = "TIME_OUT";
    }
}

string EniesLobbyBattle::getResult() const {
    // TODO: implement
    stringstream ss;
    ss  << context.resultCode << " "
        << context.turnCount << " "
        << context.morale << " "
        << context.alarmLevel << " "
        << context.rescueProgress << " "
        << context.escapeProgress << " "
        << context.busterCallTimer;

    return ss.str();
}

Building* EniesLobbyBattle::getBuilding(Building** arr, int count, const string& targetName) {
    for (int i = 0; i < count; i++) {
        if (arr[i]->getName() == targetName) {
            return arr[i];
        }
    }
    return nullptr;
}

Character* EniesLobbyBattle::getCharacter(Character** arr, int count, const string& targetName) {
    for (int i = 0; i < count; i++) {
        if (arr[i]->getName() == targetName) {
            return arr[i];
        }
    }
    return nullptr;
}

Character* EniesLobbyBattle::findFirstAliveCP9() {
    for (int i = 0; i < cp9Count; i++) {
        if (cp9Agents[i]->isAlive()) { 
            return cp9Agents[i];
        }
    }
    return nullptr;
}

Character* EniesLobbyBattle::findFirstAliveStrawHat() {
    for (int i = 0; i < strawHatCount; i++) {
        if (strawHats[i]->isAlive()) {
            return strawHats[i];
        }
    }
    return nullptr; 
}

Character* EniesLobbyBattle::findLowestHpStrawHat() {
    Character* lowestHpMember = nullptr;
    for (int i = 0; i < strawHatCount; i++) {
        if (strawHats[i]->isAlive()) { 
            if (lowestHpMember == nullptr || strawHats[i]->getHP() < lowestHpMember->getHP()) {
                lowestHpMember = strawHats[i];
            }
            
        }
    }
    
    return lowestHpMember;
}

bool EniesLobbyBattle::isAllDefeated(Character** team, int count) const {
    for (int i = 0; i < count; i++) {
        if (team[i]->isAlive()) {
            return false; 
        }
    }
    return true; 
}
    
