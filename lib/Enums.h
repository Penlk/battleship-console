#pragma once
#include <string>
#include <cassert>

namespace EnumGames {

enum class ResultCommand {Exit, Correct, Failed};
enum class TypeShot {Miss, Hit, Kill};
enum class Rotation {Vertical, Horizontal};
enum class NameStrategies {Ordered, Custom};
enum class Roles {Nobody, Slave, Master};

std::string ConvertTypeShotToString(TypeShot shot);

TypeShot ConvertStringToTypeShot(const std::string& shot);

std::string ConvertResultCommandToString(ResultCommand command);

};
