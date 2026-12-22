#include "can_xml/convert.hpp"

#include "can_xml/msg/can_metadata.hpp"

namespace can_xml {

can_xml::CANIDMeta create_meta(can_xml::msg::CANMetadata& msg) {
    can_xml::CANIDMeta meta{};
    meta.id.id = msg.id;
    meta.name = msg.name;
    meta.ros_publish = msg.ros_publish;
    meta.extended_format = msg.extended_format;
    meta.data_type = static_cast<can_xml::MessageDataType>(msg.data_type.type);
    return meta;
}

std::vector<can_xml::CANIDMeta> convert_message(can_xml::msg::CANMetadataList& msg) {
    std::vector<can_xml::CANIDMeta> entries;
    for (auto& meta : msg.metadata)
        entries.push_back(create_meta(meta));
    return entries;
}

} // namespace can_xml
