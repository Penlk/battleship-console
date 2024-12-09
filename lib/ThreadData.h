#pragma once
#include <string>
#include "Playing.h"

class Role {
public:
    virtual void WidthMethod(FieldProgram&, FieldEnemy&) {};

    virtual void HeightMethod(FieldProgram&, FieldEnemy&) {};

    virtual void ShipMethod(FieldProgram&, FieldEnemy&) {};
};

class Master : public Role {
//    void strategy
};

class Slave : public Role {

};

class Player {
protected:
    

public:

    void SetStrategy();

    void GetShot();

    void TakeShot();

    void SetResult();

    void IsFinished();

    void IsWin();

    void IsLose();

    void Dump();

    void Load();
};

enum ResultParse {Exit, Correct, Failed};

class CommandParser {
public:
    std::pair<std::string, ResultParse> ParseCommand(std::string cmd, Game& game);
};