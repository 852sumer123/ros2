#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <count_up_interfaces/action/count_up.hpp>
#include <memory>

using CountUp = count_up_interfaces::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ServerGoalHandle<CountUp>;

class CountUpServer : public rclcpp::Node {
public:
    CountUpServer() : Node("count_up_server") {
        server_ = rclcpp_action::create_server<CountUp>(
            this,
            "count_up",
            std::bind(&CountUpServer::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
            std::bind(&CountUpServer::handle_cancel, this, std::placeholders::_1),
            std::bind(&CountUpServer::handle_accepted, this, std::placeholders::_1)
        );
    }

private:
    rclcpp_action::Server<CountUp>::SharedPtr server_;

    rclcpp_action::GoalResponse handle_goal(
        const rclcpp_action::GoalUUID & uuid,
        std::shared_ptr<const CountUp::Goal> goal) {
        (void)uuid;
        if (goal->target <= 0) {
            RCLCPP_INFO(this->get_logger(), "Rejected goal: target=%d", goal->target);
            return rclcpp_action::GoalResponse::REJECT;
        }
        RCLCPP_INFO(this->get_logger(), "Accepted goal: target=%d", goal->target);
        return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
    }

    rclcpp_action::CancelResponse handle_cancel(
        const std::shared_ptr<GoalHandleCountUp> goal_handle) {
        (void)goal_handle;
        RCLCPP_INFO(this->get_logger(), "Cancel request received");
        return rclcpp_action::CancelResponse::ACCEPT;
    }

    void handle_accepted(const std::shared_ptr<GoalHandleCountUp> goal_handle) {
        std::thread{std::bind(&CountUpServer::execute, this, goal_handle)}.detach();
    }

    void execute(const std::shared_ptr<GoalHandleCountUp> goal_handle) {
        auto goal = goal_handle->get_goal();
        auto feedback = std::make_shared<CountUp::Feedback>();
        auto result = std::make_shared<CountUp::Result>();

        for (int i = 1; i <= goal->target; ++i) {
            if (goal_handle->is_canceling()) {
                result->final_count = i - 1;
                goal_handle->canceled(result);
                RCLCPP_INFO(this->get_logger(), "Canceled at count=%d", i - 1);
                return;
            }
            feedback->current_count = i;
            goal_handle->publish_feedback(feedback);
            RCLCPP_INFO(this->get_logger(), "Feedback: %d", i);
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        result->final_count = goal->target;
        goal_handle->succeed(result);
        RCLCPP_INFO(this->get_logger(), "Succeeded: final_count=%d", result->final_count);
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CountUpServer>());
    rclcpp::shutdown();
    return 0;
}