#ifndef CAN_XML_XML_PARSE_HPP
#define CAN_XML_XML_PARSE_HPP

#include <tinyxml2.h>

#include <vector>
#include <string_view>

#include "can_xml/common.hpp"

namespace can_xml {

std::vector<can_xml::CANIDMeta> parse_xml(tinyxml2::XMLElement* root);

std::vector<CANIDMeta> parse_xml(const std::string_view content);

} // namespace can_xml

#endif // CAN_XML_XML_PARSE_HPP
