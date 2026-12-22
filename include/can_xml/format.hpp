#ifndef CAN_XML_FORMAT_HPP
#define CAN_XML_FORMAT_HPP

#include <cstdint>
#include <cstring>

#include "can_xml/common.hpp"

namespace can_xml {

// Handle raw bytes for printing
std::string format_bytes(const uint8_t* data, size_t length);

// Format version data for printing, handle version error codes
std::string format_version(const uint8_t* data);

// Return the string representation of the state
std::string format_state(uint8_t state);

// Format the data from a can frame based on the specified type from its metadata
std::string format(const uint8_t* data, size_t length, can_xml::MessageDataType type);

} // namespace can_xml

#endif // CAN_XML_FORMAT_HPP
