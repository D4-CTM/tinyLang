#include "baseNode.hpp"
const char *identifyDataType(DataType dt) {
  switch (dt) {
  case DataType::Bool:
    return "Bool";
  case DataType::Int:
    return "Int";
  case DataType::Void:
    return "Void";
  default:
    return "Unknown";
  }
}
