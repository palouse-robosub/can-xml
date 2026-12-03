#ifndef CAN_XML_FORMAT_HPP
#define CAN_XML_FORMAT_HPP

#include <cstdint>
#include <cstring>
#include <stdexcept>

#include "can_xml/common.hpp"

namespace can_xml {

// Handle raw bytes for printing
std::string format_bytes(const uint8_t* data, size_t length);

// Format version data for printing, handle version error codes
std::string format_version(const uint8_t* data);

// Return the string representation of the state
std::string format_state(uint8_t state);

// Convert an array of raw bytes into a specific type, the length of the array must be at least the size of the type
template <typename T>
T convert(const uint8_t* data, size_t length) {
    if (length != sizeof(T))
        std::invalid_argument("Length of byte array does not match specified type size!");
    T result{}; // reinterpret as specified type
    std::memcpy(&result, data, sizeof(T));
    return result;
}

// Format the data from a can frame based on the specified type from its metadata
template <typename Frame>
inline std::string format(const Frame& frame, can_xml::MessageDataType type) {
    switch(type) {
    case can_xml::MessageDataType::Unspecified: return format_bytes(frame.data, frame.len);
    case can_xml::MessageDataType::Version:     return format_version(frame.data);
    case can_xml::MessageDataType::State:       return format_state(convert<uint8_t>(frame.data, frame.len));
    case can_xml::MessageDataType::Bool:        return std::to_string(convert<bool>(frame.data, frame.len));
    case can_xml::MessageDataType::UInt32:      return std::to_string(convert<uint32_t>(frame.data, frame.len));
    case can_xml::MessageDataType::Int32:       return std::to_string(convert<int32_t>(frame.data, frame.len));
    case can_xml::MessageDataType::Float32:     return std::to_string(convert<float>(frame.data, frame.len));
    default: throw std::invalid_argument("Unhandled can message type!");
    }
}

} // namespace can_xml

#endif // CAN_XML_FORMAT_HPP
