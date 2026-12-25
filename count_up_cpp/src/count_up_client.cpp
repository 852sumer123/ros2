#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <count_up_interfaces/action/count_up.hpp>
#include <memory>
#include <cstdlib>

using CountUp = count_up_interfaces::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ClientGoalHandle<CountUp>;

class CountUpClient : public rclcpp::Node {
public:
    CountUpClient() : Node("count_up_client") {
        client_ = rclcpp_action::create_client<CountUp>(this, "count_up");
    }

    void send_goal(int target, bool cancel_after_3) {
        while (!client_->wait_for_action_server(std::chrono::seconds(1))) {
            RCLCPP_INFO(this->get_logger(), "Waiting for action server...");
        }

        auto goal = CountUp::Goal();
        goal.target = target;

        auto send_goal_options = rclcpp_action::Client<CountUp>::SendGoalOptions();
        send_goal_options.goal_response_callback =
            [this](std::shared_ptr<GoalHandleCountUp> goal_handle) {
                if (!goal_handle) {
                    RCLCPP_INFO(this->get_logger(), "Goal was rejected by server");
                } else {
                    RCLCPP_INFO(this->get_logger(), "Goal accepted by server");
                }
            };

        send_goal_options.feedback_callback =
            [this, cancel_after_3](std::shared_ptr<GoalHandleCountUp> goal_handle,
                                   const std::shared_ptr<const CountUp::Feedback> feedback) {
                (void)goal_handle;
                RCLCPP_INFO(this->get_logger(), "Feedback: %d", feedback->current_count);
                if (cancel_after_3 && feedback->current_count == 3) {
                    RCLCPP_INFO(this->get_logger(), "Canceling after 3...");
                    // 通过全局句柄取消，这里简化在 result 回调前发取消
                    rclcpp_action::Client<CountUp>::CancelRequest req;
                    client_->async_cancel_all_goals();
                }
            };

        send_goal_options.result_callback =
            [this](const GoalHandleCountUp::WrappedResult & result) {
                switch (result.code) {
                    case rclcpp_action::ResultCode::SUCCEEDED:
                        RCLCPP_INFO(this->get_logger(), "SUCCEEDED final_count=%d", result.result->final_count);
                        break;
                    case rclcpp_action::ResultCode::CANCELED:
                        RCLCPP_INFO(this->get_logger(), "CANCELED final_count=%d", result.result->final_count);
                        break;
                    default:
                        RCLCPP_INFO(this->get_logger(), "ABORTED");
                        break;
                }
                rclcpp::shutdown();
            };

        client_->async_send_goal(goal, send_goal_options);
    }

private:
    rclcpp_action::Client<CountUp>::SharedPtr client_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    int target = 5;
    bool cancel = false;
    if (argc >= 2) target = std::atoi(argv[1]);
    if (argc >= 3 && std::string(argv[2]) == "cancel") cancel = true;

    auto node = std::make_shared<CountUpClient>();
    node->send_goal(target, cancel);
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}