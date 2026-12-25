cmake_minimum_required(VERSION 3.20)
project(count_up_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(count_up_interfaces REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(count_up_server src/count_up_server.cpp)
target_link_libraries(count_up_server
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  count_up_interfaces::count_up_interfaces
)

add_executable(count_up_client src/count_up_client.cpp)
target_link_libraries(count_up_client
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  count_up_interfaces::count_up_interfaces
)

install(TARGETS
  count_up_server
  count_up_client
  DESTINATION lib/${PROJECT_NAME}
)
ament_package()
