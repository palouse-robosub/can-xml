#include "can_xml/format.hpp"

#include <ios>
#include <iomanip>
#include <sstream>

namespace can_xml {

// Handle raw bytes for printing
[[maybe_unused]] std::string format_bytes(const uint8_t* data, size_t length) {
    std::stringstream stream;
    if (length == 0)
        return stream.str();
    stream << std::hex << std::setfill('0') << std::setw(2) << data[0]; // pad with at 2 '0's and interpret numbers as hex
    for (size_t i = 1; i < length; ++i)
        stream << " " << data[i];
    return stream.str();
}

// Format version data for printing, handle version error codes. Assumes little-endian, i.e. LSB first.
[[maybe_unused]] std::string format_version(const uint8_t* data) {
    if (data[3]] == 0xFF) { // version error code
        switch (data[0]) {
        case 0x1U: throw std::runtime_error("Invalid length, prefix, or trailing separator!");
        case 0x2U: throw std::runtime_error("Non-digit character in a component!");
        case 0x3U: throw std::runtime_error("Component exceeds 255!");
        case 0x4U: throw std::runtime_error("Empty component!");
        case 0x5U: throw std::runtime_error("Component count is not three!");
        default: throw std::runtime_error("Unknown version error code!");
        }
    }
    std::stringstream stream;
    stream << std::hex << std::setfill('0') << std::setw(2) << data[1];
    for (size_t i = 2; i < 3; ++i)
        stream << "." << data[i];
    stream << std::hex << data[3];
    return stream.str();
}

// Return the string representation of the state.
[[maybe_unused]] std::string format_state(uint8_t state) {
    switch (state) {
    case 0:  return "STARTUP";  break;
    case 1:  return "HOLDING";  break;
    case 2:  return "NAV";      break;
    case 3:  return "TASK";     break;
    case 4:  return "TELEOP";   break;
    case 5:  return "DISABLED"; break;
    case 6:  return "FAULT";    break;
    default: throw std::invalid_argument("Unhandled state!");
    }
}

} // namespace can_xml
