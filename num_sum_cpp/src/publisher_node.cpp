#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/int32_multi_array.hpp>

using namespace std::chrono_literals;

class PublisherNode : public rclcpp::Node {
public:
    PublisherNode() : Node("num_publisher") {
        pub_ = this->create_publisher<std_msgs::msg::Int32MultiArray>("num_topic", 10);
        timer_ = this->create_wall_timer(1s, [this]() {
            std_msgs::msg::Int32MultiArray msg;
            msg.data = {10, 20};
            pub_->publish(msg);
            RCLCPP_INFO(this->get_logger(), "发布: num1=%d, num2=%d", msg.data[0], msg.data[1]);
        });
    }
private:
    rclcpp::Publisher<std_msgs::msg::Int32MultiArray>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PublisherNode>());
    rclcpp::shutdown();
    return 0;
}