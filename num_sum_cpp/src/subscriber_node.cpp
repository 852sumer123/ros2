#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/int32_multi_array.hpp>

class SubscriberNode : public rclcpp::Node {
public:
    SubscriberNode() : Node("num_subscriber") {
        sub_ = this->create_subscription<std_msgs::msg::Int32MultiArray>(
            "num_topic", 10,
            [this](const std_msgs::msg::Int32MultiArray::SharedPtr msg) {
                int n1 = msg->data[0];
                int n2 = msg->data[1];
                RCLCPP_INFO(this->get_logger(), "接收: num1=%d, num2=%d => 和=%d", n1, n2, n1 + n2);
            });
    }
private:
    rclcpp::Subscription<std_msgs::msg::Int32MultiArray>::SharedPtr sub_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SubscriberNode>());
    rclcpp::shutdown();
    return 0;
}