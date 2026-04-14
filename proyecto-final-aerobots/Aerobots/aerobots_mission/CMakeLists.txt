cmake_minimum_required(VERSION 3.8)
project(aerobots_mission)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ──────────────────────────────────────────────
# Dependencias
# ──────────────────────────────────────────────
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(behaviortree_cpp_v3 REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav2_msgs REQUIRED)
find_package(action_msgs REQUIRED)
find_package(ament_index_cpp REQUIRED)

set(DEPS
  rclcpp
  rclcpp_lifecycle
  std_msgs
  std_srvs
  behaviortree_cpp_v3
  geometry_msgs
  nav2_msgs
  action_msgs
  ament_index_cpp
)

# ──────────────────────────────────────────────
# Includes
# ──────────────────────────────────────────────
include_directories(include)

# ──────────────────────────────────────────────
# Librería interna de misión
# ──────────────────────────────────────────────
add_library(${PROJECT_NAME}_core
  src/mission_executor.cpp
  src/task_lifecycle_node.cpp
  src/bt_task_node.cpp
  src/bt_nodes/dialog_nodes.cpp
  src/bt_nodes/navigation_nodes.cpp
  src/bt_nodes/supervision_nodes.cpp
  src/bt_nodes/emergency_nodes.cpp
)

ament_target_dependencies(${PROJECT_NAME}_core ${DEPS})

# ──────────────────────────────────────────────
# Ejecutable principal con main
# ──────────────────────────────────────────────
add_executable(mission_main
  src/main.cpp
)

target_link_libraries(mission_main
  ${PROJECT_NAME}_core
)

ament_target_dependencies(mission_main ${DEPS})

# ──────────────────────────────────────────────
# Instalación
# ──────────────────────────────────────────────
install(TARGETS
  ${PROJECT_NAME}_core
  mission_main
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)

install(DIRECTORY bt_trees
  DESTINATION share/${PROJECT_NAME}
)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/launch)
  install(DIRECTORY launch
    DESTINATION share/${PROJECT_NAME}
  )
endif()

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/config)
  install(DIRECTORY config
    DESTINATION share/${PROJECT_NAME}
  )
endif()

ament_package()