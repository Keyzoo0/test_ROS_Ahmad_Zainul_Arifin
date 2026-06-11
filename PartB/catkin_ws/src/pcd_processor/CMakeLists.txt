cmake_minimum_required(VERSION 3.0.2)
project(pcd_processor)

add_compile_options(-std=c++14 -Wall -Wextra)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  sensor_msgs
  std_msgs
  pcl_ros
  pcl_conversions
  dynamic_reconfigure
  message_generation
)
find_package(PCL REQUIRED COMPONENTS common io)

add_service_files(FILES SavePcd.srv)
generate_messages(DEPENDENCIES std_msgs)

generate_dynamic_reconfigure_options(cfg/Rotation.cfg)

catkin_package(
  INCLUDE_DIRS include
  LIBRARIES cloud_transformer
  CATKIN_DEPENDS roscpp sensor_msgs std_msgs pcl_ros pcl_conversions
                 dynamic_reconfigure message_runtime
)

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
)

# Library transformasi murni (tanpa ROS) agar dapat di-unit-test.
add_library(cloud_transformer src/cloud_transformer.cpp)
target_link_libraries(cloud_transformer ${PCL_LIBRARIES})

add_executable(pcd_processor_node src/pcd_processor_node.cpp)
add_dependencies(pcd_processor_node
  ${PROJECT_NAME}_gencfg
  ${PROJECT_NAME}_generate_messages_cpp
)
target_link_libraries(pcd_processor_node
  cloud_transformer
  ${catkin_LIBRARIES}
  ${PCL_LIBRARIES}
)

install(TARGETS pcd_processor_node cloud_transformer
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)
install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
)
install(DIRECTORY launch rviz data
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)

if(CATKIN_ENABLE_TESTING)
  catkin_add_gtest(test_cloud_transformer test/test_cloud_transformer.cpp)
  target_link_libraries(test_cloud_transformer
    cloud_transformer
    ${PCL_LIBRARIES}
  )
endif()
