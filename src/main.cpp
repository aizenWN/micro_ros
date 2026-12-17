#include <Arduino.h>

#include "Encoder.h"

//--- micro-ROS lib ---
#include <micro_ros_platformio.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

//--- estrucutra de mensaje ---
#include <std_msgs/msg/int32.h>

rcl_publisher_t publisher;
std_msgs__msg__Int32 msg;
rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;

Encoder encorder(GPIO_NUM_4, GPIO_NUM_5);

void setup() {
  Serial.begin(115200);
  set_microros_serial_transports(Serial);
  delay(2000);

  encorder.begin();

  allocator = rcl_get_default_allocator();
  rclc_support_init(&support, 0, NULL, &allocator);  
  rclc_node_init_default(&node, "esp32_topics", "", &support);

  rclc_publisher_init_default(
    &publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
    "esp32_encorder");
}

void loop() {
  msg.data = encorder.leer();
  rcl_publish(&publisher, &msg, NULL);
  delay(100);
}
