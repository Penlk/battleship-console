#pragma once
#include <string>
#include <cassert>

namespace EnumGames {

enum ResultCommand {Exit, Correct, Failed};
enum TypeShot {Miss, Hit, Kill};
enum Rotation {Vertical, Horizontal};
enum NameStrategies {Ordered, Custom};
enum Roles {Nobody, Slave, Master};

std::string ConvertTypeShotToString(TypeShot shot);

TypeShot ConvertStringToTypeShot(std::string shot);

std::string ConvertResultCommandToString(ResultCommand command);

};