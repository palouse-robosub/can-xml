#ifndef CAN_XML_PUBLISHER_HPP
#define CAN_XML_PUBLISHER_HPP

#include <memory>

#include <rclcpp/node.hpp>
#include <rclcpp/node_options.hpp>
#include <rclcpp/qos.hpp>

#include "can_xml/msg/can_metadata_list.hpp"

namespace can_xml {

class MetadataPublisher : public rclcpp::Node {
private:
    static inline const auto keep_last_profile = rclcpp::QoS(10).reliable().transient_local().keep_last(1);

    std::shared_ptr<rclcpp::Publisher<can_xml::msg::CANMetadataList>> m_publisher;
public:
    MetadataPublisher(const rclcpp::NodeOptions& options);
};

} // namespace can_xml

#endif // CAN_XML_PUBLISHER_HPP
