#ifndef CAN_XML_CONVERT_HPP
#define CAN_XML_CONVERT_HPP

#include <vector>

#include "can_xml/common.hpp"
#include "can_xml/msg/can_metadata_list.hpp"

namespace can_xml {

std::vector<can_xml::CANIDMeta> convert_message(can_xml::msg::CANMetadataList& msg);

} // namespace can_xml

#endif // CAN_XML_CONVERT_HPP
