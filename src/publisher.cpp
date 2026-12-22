#include "can_xml/publisher.hpp"

#include <tinyxml2.h>

#include <rclcpp_components/register_node_macro.hpp>
#include <ament_index_cpp/get_resource.hpp>

#include "can_xml/common.hpp"
#include "can_xml/msg/can_metadata.hpp"
#include "can_xml/msg/message_data_type.hpp"
#include "can_xml/xml_parse.hpp"

namespace can_xml {

can_xml::msg::MessageDataType get_msg_data_type(can_xml::MessageDataType type) {
    can_xml::msg::MessageDataType msg{};
    msg.type = static_cast<uint8_t>(type);
    return msg;
}

can_xml::msg::CANMetadata create_meta_msg(can_xml::CANIDMeta& meta) {
    can_xml::msg::CANMetadata msg{};
    msg.id = meta.id.id;
    msg.name = meta.name;
    msg.ros_publish = meta.ros_publish;
    msg.extended_format = meta.extended_format;
    msg.data_type = get_msg_data_type(meta.data_type);
    return msg;
}

MetadataPublisher::MetadataPublisher(const rclcpp::NodeOptions& options) : Node("can_xml_metadata_publisher", options) {
    m_publisher = create_publisher<can_xml::msg::CANMetadataList>("can_metadata", keep_last_profile);

    try {
        std::string content;
        auto found = ament_index_cpp::get_resource("can_ids", "can_xml", content);
        if (!found)
            RCLCPP_FATAL(get_logger(), "Resource file not found!");
        auto parsed = can_xml::parse_xml(content.data());
        can_xml::msg::CANMetadataList msg{};
        for (auto& meta : parsed)
            msg.metadata.push_back(create_meta_msg(meta));
        m_publisher->publish(msg);
    } catch (const std::exception& exception) {
        RCLCPP_FATAL(get_logger(), "Failed to create parse CAN IDs: %s", exception.what());
    }
}

} // namespace can_xml

RCLCPP_COMPONENTS_REGISTER_NODE(can_xml::MetadataPublisher) // register ros component, used in launch file
