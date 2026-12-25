# ROS2 任务2：Action 计数器

## 编译
colcon build --packages-select count_up_interfaces
colcon build --packages-select count_up_cpp

## 运行服务端
source install/count_up_interfaces/share/count_up_interfaces/package.bash
source install/count_up_cpp/share/count_up_cpp/package.bash
./install/count_up_cpp/lib/count_up_cpp/count_up_server

## 运行客户端
./install/count_up_cpp/lib/count_up_cpp/count_up_client 5
./install/count_up_cpp/lib/count_up_cpp/count_up_client 0
./install/count_up_cpp/lib/count_up_cpp/count_up_client 10 cancel