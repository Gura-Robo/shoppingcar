#include <Arduino.h>
#include <Stream.h>
#include <Esp32PcntEncoder.h>
#include <Esp32McpwmMotor.h>
#include <PidController.h>
#include <Kinematics.h>
#include "rcutils/error_handling.h"
#include "rcutils/logging_macros.h"

#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

// Define error checking macro
#define RCCHECK(fn)                  \
    {                                \
        rcl_ret_t temp_rc = fn;      \
        if ((temp_rc != RCL_RET_OK)) \
        {                            \
            error_loop();            \
        }                            \
    }

void error_loop()
{
    while (1)
    {
        delay(100);
    }
}

// 通信方式选择宏定义
#define COMM_MODE_WIFI 0
#define COMM_MODE_UART 1
#define COMM_MODE COMM_MODE_UART // 切换通信方式

// UART参数定义
#define UART_BAUD_RATE 115200

#define UART_RX_PIN 18 // 使用未被占用的 GPIO 作为 RX 引脚
#define UART_TX_PIN 17 // 使用未被占用的 GPIO 作为 TX 引脚

// 修改后（明确使用 UART1，选择未被占用的 GPIO）
// #define UART_RX_PIN 46  // UART1 默认 RX 引脚
// #define UART_TX_PIN 47  // UART1 默认 TX 引脚

// #define IMU_UART_RX_PIN 18 // 陀螺仪串口引脚
// #define IMU_UART_TX_PIN 19
// #define IMU_UART_BAUD 115200

// 电机驱动引脚 - 使用MCPWM0
#define MOTOR1_PWM_A 6 // MCPWM0A
#define MOTOR1_PWM_B 7 // MCPWM0B
#define MOTOR2_PWM_A 8 // MCPWM1A
#define MOTOR2_PWM_B 9 // MCPWM1B

// // 编码器引脚 - 使用不与其他功能冲突的GPIO
// #define ENCODER1_A 21 // PCNT input
// #define ENCODER1_B 45 // PCNT input
// #define ENCODER2_A 46 // PCNT input
// #define ENCODER2_B 47 // PCNT input

// 编码器引脚 - 使用不与其他功能冲突的GPIO
#define ENCODER1_A 1 // PCNT input
#define ENCODER1_B 2 // PCNT input
#define ENCODER2_A 3 // PCNT input
#define ENCODER2_B 4 // PCNT input

// #define WIFI_SSID='"s6607"'
// #define WIFI_PASS="S6607s6607"
// #define AGENT_IP='"192.168.1.117"'
// #define AGENT_PORT=8888

// 引入Microros相关的库
#include <micro_ros_platformio.h>
#include <WiFi.h>
#include <rcl/rcl.h>

#include "rclc/init.h"
#include <rcl/context.h>
#include <rcl/error_handling.h>
#include <rcl/init.h>
#include <rcl/init_options.h>
#include <rcutils/logging_macros.h>
#include <std_msgs/msg/int32.h> // 添加标准整型消息头文件

// 声明 set_microros_serial_transports 函数原型
// extern "C" void set_microros_serial_transports(HardwareSerial* serial);
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <geometry_msgs/msg/twist.h>
#include <nav_msgs/msg/odometry.h>
#include <micro_ros_utilities/string_utilities.h> // 引入字符串内存分配初始化工具
#include <rosidl_runtime_c/string_functions.h>

// 声明一些相关的结构体对象
rcl_allocator_t allocator;             // 内存分配器，用于动态内存分配管理
rclc_support_t support;                // 用于存储时钟，内存分配器和上下文，用于提供支持
rclc_executor_t executor;              // 执行器，用于管理订阅和计时器回调的执行
rcl_node_t node;                       // 节点，用于创建节点
rcl_subscription_t sub_cmd_vel;        // 创建一个订阅者
geometry_msgs__msg__Twist msg_cmd_vel; // 订阅到的数据存储到这里

rcl_publisher_t pub_odom;         // 创建一个里程计发布者
nav_msgs__msg__Odometry msg_odom; // 里程计消息存储到这里
rcl_timer_t timer;                // 定时器，可以定时调用某个函数

Esp32PcntEncoder encoders[2]; // 创建一个数组COMM_MODE_UART用于存储两个编码器
Esp32McpwmMotor motor;        // 创建一个名为motor的对象，用于控制电机
PidController pid_controller[2];
Kinematics kinematics;

rcl_publisher_t pub_control;      // 控制信号发布者
std_msgs__msg__Int32 msg_control; // 控制信号消息
rcl_subscription_t sub_control;   // 控制信号订阅者

float target_linear_speed = 0.0;  // 单位 毫米每秒
float target_angular_speed = 0.0; // 单位 弧度每秒
float out_left_speed = 0.0;       // 输出的左右轮速度，不是反馈的左右轮速度
float out_right_speed = 0.0;

// 定时器的回调函数
void timer_callback(rcl_timer_t *timer, int64_t last_call_time)
{
    static uint32_t last_check = 0;
    static bool agent_connected = false;

    // 1. 检查 Agent 连接状态并进行诊断
    if (!agent_connected || millis() - last_check > 1000)
    {
        last_check = millis();

        // 进行连接诊断
#if COMM_MODE == COMM_MODE_WIFI
        bool wifi_ok = WiFi.status() == WL_CONNECTED;
#else
        bool wifi_ok = true; // 串口模式下始终为true
#endif
        bool sync_ok = rmw_uros_epoch_synchronized();
        agent_connected = rmw_uros_ping_agent(100, 2) == RMW_RET_OK;

        if (!agent_connected)
        {
            static uint32_t last_diag = 0;
            if (millis() - last_diag > 1000)
            {
                Serial.println("\n=== 连接诊断 ===");
#if COMM_MODE == COMM_MODE_WIFI
                Serial.printf("- WiFi: %s (RSSI: %d dBm)\n",
                              wifi_ok ? "已连接" : "未连接",
                              WiFi.RSSI());
                Serial.printf("- IP地址: %s\n", WiFi.localIP().toString().c_str());
#else
                Serial.println("- 串口通信模式");
#endif
                Serial.printf("- 时间同步: %s\n",
                              sync_ok ? "正常" : "未同步");
                Serial.printf("- Agent连接: %s\n",
                              agent_connected ? "已连接" : "断开");
                Serial.println("===============\n");

                last_diag = millis();
            }

            // 尝试修复连接
#if COMM_MODE == COMM_MODE_WIFI
            if (!wifi_ok)
            {
                WiFi.reconnect();
            }
            else
#endif
                if (!sync_ok)
            {
                rmw_uros_sync_session(100);
            }
            return;
        }
    }

    // 2. 获取里程计数据
    odom_t odom = kinematics.get_odom();

    // 3. 检查数据有效性
    if (isnan(odom.x) || isnan(odom.y) || isnan(odom.angle))
    {
        Serial.println("里程计数据无效");
        return;
    }

    // 4. 更新消息
    int64_t stamp = rmw_uros_epoch_millis();
    msg_odom.header.stamp.sec = static_cast<int32_t>(stamp / 1000);
    msg_odom.header.stamp.nanosec = static_cast<int32_t>((stamp % 1000) * 1e6);

    msg_odom.pose.pose.position.x = odom.x;
    msg_odom.pose.pose.position.y = odom.y;
    msg_odom.pose.pose.orientation.w = cos(odom.angle * 0.5);
    msg_odom.pose.pose.orientation.x = 0;
    msg_odom.pose.pose.orientation.y = 0;
    msg_odom.pose.pose.orientation.z = sin(odom.angle * 0.5);
    msg_odom.twist.twist.linear.x = odom.linear_speed;
    msg_odom.twist.twist.angular.z = odom.angular_speed;

    // 5. 发布消息
    rcl_ret_t ret = rcl_publish(&pub_odom, &msg_odom, NULL);
    if (ret != RCL_RET_OK)
    {
        static uint32_t last_error_print = 0;
        if (millis() - last_error_print > 1000)
        { // 限制错误打印频率
            // 输出错误代码含义
            Serial.printf("发布失败，错误代码: %d (", ret);
            switch (ret)
            {
            case RCL_RET_ERROR:
                Serial.print("RCL_RET_ERROR");
                break;
            case RCL_RET_TIMEOUT:
                Serial.print("RCL_RET_TIMEOUT");
                break;
            case RCL_RET_INVALID_ARGUMENT:
                Serial.print("RCL_RET_INVALID_ARGUMENT");
                break;
            default:
                Serial.print("UNKNOWN");
            }
            Serial.println(")");

            // 输出调试信息
            Serial.printf("当前数据: x=%.3f, y=%.3f, angle=%.3f\n",
                          msg_odom.pose.pose.position.x,
                          msg_odom.pose.pose.position.y,
                          kinematics.get_odom().angle);

            // 检查时间同步状态
            Serial.printf("时间同步状态: %s\n",
                          rmw_uros_epoch_synchronized() ? "已同步" : "未同步");

            // 检查WiFi状态
            Serial.printf("WiFi状态: %s (信号强度: %d dBm)\n",
                          WiFi.status() == WL_CONNECTED ? "已连接" : "未连接",
                          WiFi.RSSI());

            last_error_print = millis();
        }

        // 尝试重新同步
        rmw_uros_sync_session(100);
        agent_connected = false;
        return;
    }

    // 发布成功后的调试输出（限制频率）
    static uint32_t last_success_print = 0;
    if (millis() - last_success_print > 5000)
    { // 每5秒打印一次
        Serial.println("里程计数据发布成功");
        last_success_print = millis();
    }
}

void twist_callback(const void *msg_in)
{
    // 将受到的消息指针转换成 geometry_msgs__msg__Twist 类型的指针
    const geometry_msgs__msg__Twist *msg = (const geometry_msgs__msg__Twist *)msg_in;
    target_linear_speed = msg->linear.x * 1000;
    target_angular_speed = msg->angular.z;
    kinematics.kinematics_inverse(target_linear_speed, target_angular_speed, &out_left_speed, &out_right_speed);
    Serial.printf("OUT:left_speed=%f,right_speed=%f\n", out_left_speed, out_right_speed);
    pid_controller[0].update_target(out_left_speed);
    pid_controller[1].update_target(out_right_speed);
}

// 添加控制信号订阅者回调函数
void control_callback(const void *msg_in)
{
    const std_msgs__msg__Int32 *msg = (const std_msgs__msg__Int32 *)msg_in;
    Serial.printf("收到控制信号: %d\n", msg->data);

    // 根据信号值执行不同操作
    switch (msg->data)
    {
    case 1:
        Serial.println("执行模式1操作");
        // 执行模式1操作
        break;
    case 2:
        Serial.println("执行模式2操作");
        // 执行模式2操作
        break;
    case 3:
        Serial.println("执行模式3操作");
        // 执行模式3操作
        break;
        // 添加更多case...
    }
}

// 单独创建一个任务运行 micro-ROS 相当于一个线程
void microros_task(void *args)
{
    rcl_ret_t ret;
    // rclc_support_t support = {0}; // 直接初始化为零结构体（修复错误1）
    // rclc_support_t *support_ptr = &support;

    // 1. WiFi/串口连接初始化（已由 platformio.ini 配置自动完成）
#if COMM_MODE == COMM_MODE_UART
    Serial.println("正在初始化micro-ROS串口传输...");
    set_microros_serial_transports(Serial2); // 调用新增的串口传输初始化函数
    Serial.println("初始化micro-ROS串口传输完成");
#else
    Serial.println("正在连接WiFi9999...");
    IPAddress agent_ip;
    agent_ip.fromString("192.168.1.117");
    set_microros_wifi_transports("s6607", "S6607s6607", agent_ip, 8888);
#endif

    // 等待WiFi连接
#if COMM_MODE == COMM_MODE_WIFI
    int wifi_retry = 0;
    while (WiFi.status() != WL_CONNECTED && wifi_retry < 10)
    {
        delay(1000);
        Serial.printf("WiFi连接重试 %d/10\n", ++wifi_retry);
    }

    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi连接失败!");
        return;
    }

    Serial.printf("WiFi已连接! IP: %s\n", WiFi.localIP().toString().c_str());
#else
    Serial.println("串口通信模式，无需WiFi连接。");
#endif

    // 2. micro-ROS初始化
    // 2. 初始化内存分配器
    allocator = rcl_get_default_allocator();
    Serial.println("正在初始化内存分配器...");

    // 检查分配器有效性（避免无效分配器导致后续错误）
    if (allocator.allocate == NULL || allocator.deallocate == NULL)
    {
        Serial.println("错误：内存分配器初始化失败（allocate/deallocate为NULL）");
        while (true)
        {
            delay(1000);
        } // 进入死循环，避免任务退出
    }

    // rclc_support_init(&support, 0, NULL, &allocator);
    // 3. 初始化支持
    Serial.println("正在调用 rclc_support_init...");
    // RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));
    ret = rclc_support_init(&support, 0, NULL, &allocator);

    rcutils_error_string_t error_before = rcutils_get_error_string();
    Serial.printf("调用前错误信息: %s\n", error_before.str);

    rcutils_error_string_t error = rcutils_get_error_string();
    char safe_error_str[1024];                                         // 定义足够大的缓冲区
    snprintf(safe_error_str, sizeof(safe_error_str), "%s", error.str); // 确保字符串以 \0 结尾
    Serial.printf("底层错误详情: %s\n", safe_error_str);               // 此时应输出清晰的错误描述

    delay(1000);
    Serial.printf("rclc_support_init 返回错误码: %d\n", ret);

    // 错误处理：打印具体错误含义并清理资源
    if (ret != RCL_RET_OK)
    {
        // 映射错误码到文本描述
        const char *error_msg;
        switch (ret)
        {
        case RCL_RET_OK:
            error_msg = "RCL_RET_OK（成功）";
            break;
        case RCL_RET_INVALID_ARGUMENT:
            error_msg = "RCL_RET_INVALID_ARGUMENT（参数无效）";
            break;
        case RCL_RET_ERROR:
            error_msg = "RCL_RET_ERROR（通用错误）";
            break;
        case RCL_RET_TIMEOUT:
            error_msg = "RCL_RET_TIMEOUT（超时）";
            break;
        default:
            error_msg = "未知错误码";
        }
        Serial.printf("错误：rclc_support_init 失败，原因: %s\n", error_msg);

        // 清理已初始化的资源（若有）
        if (support.context.impl != NULL)
        { // 改为访问 impl 成员（修复错误2）
            rcl_context_fini(&support.context);
        }

        // 进入循环打印错误，避免任务退出导致重启
        while (true)
        {
            Serial.println("错误：micro-ROS初始化失败，任务进入错误循环...");
            delay(2000); // 每2秒打印一次
        }
    }

    // 4. 初始化节点
    ret = rclc_node_init_default(&node, "fishbot_motion_control", "", &support);
    if (ret != RCL_RET_OK)
    {
        Serial.printf("节点初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 5. 初始化执行器
    ret = rclc_executor_init(&executor, &support.context, 3, &allocator);
    if (ret != RCL_RET_OK)
    {
        Serial.printf("执行器初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 6. 初始化订阅者
    ret = rclc_subscription_init_best_effort(
        &sub_cmd_vel,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist),
        "/cmd_vel");
    if (ret != RCL_RET_OK)
    {
        Serial.printf("订阅者初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 7. 添加订阅回调
    ret = rclc_executor_add_subscription(
        &executor,
        &sub_cmd_vel,
        &msg_cmd_vel,
        &twist_callback,
        ON_NEW_DATA);
    if (ret != RCL_RET_OK)
    {
        Serial.printf("添加订阅回调失败，错误码: %d\n", ret);
        // return;
    }

    // 8. 初始化消息
    // msg_odom.header.frame_id = NULL; // 初始化为NULL，后面会设置
    // msg_odom.child_frame_id = NULL;
    rosidl_runtime_c__String__init(&msg_odom.header.frame_id);
    rosidl_runtime_c__String__init(&msg_odom.child_frame_id);

    msg_odom.header.frame_id = micro_ros_string_utilities_set(
        msg_odom.header.frame_id, "odom");
    msg_odom.child_frame_id = micro_ros_string_utilities_set(
        msg_odom.child_frame_id, "base_footprint");

    // 9. 初始化发布者
    ret = rclc_publisher_init_default(
        &pub_odom,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(nav_msgs, msg, Odometry),
        "/odom");

    if (ret != RCL_RET_OK)
    {
        Serial.printf("发布者初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 9.1 初始化控制信号发布者
    ret = rclc_publisher_init_default(
        &pub_control,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
        "/fishbot_control_signal_pub");
    if (ret != RCL_RET_OK)
    {
        Serial.printf("控制信号发布者初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 9.2 初始化控制信号订阅者
    ret = rclc_subscription_init_default(
        &sub_control,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
        "/fishbot_control_signal_sub");
    if (ret != RCL_RET_OK)
    {
        Serial.printf("控制信号订阅者初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 添加新的订阅到执行器
    ret = rclc_executor_add_subscription(
        &executor,
        &sub_control,
        &msg_control,
        &control_callback,
        ON_NEW_DATA);
    if (ret != RCL_RET_OK)
    {
        Serial.printf("添加订阅回调失败，错误码: %d\n", ret);
        // return;
    }




    // 10. 初始化定时器
    ret = rclc_timer_init_default(
        &timer,
        &support,
        RCL_MS_TO_NS(50),
        timer_callback);
    if (ret != RCL_RET_OK)
    {
        Serial.printf("定时器初始化失败，错误码: %d\n", ret);
        // return;
    }

    // 11. 添加定时器到执行器
    ret = rclc_executor_add_timer(&executor, &timer);
    if (ret != RCL_RET_OK)
    {
        Serial.printf("添加定时器失败，错误码: %d\n", ret);
        // return;
    }


    // 12. 等待时间同步
    Serial.println("等待时间同步...");
    int sync_attempts = 0;
    while (!rmw_uros_epoch_synchronized() && sync_attempts < 10)
    {
        rmw_uros_sync_session(1000);
        delay(100);
        Serial.printf("同步尝试 %d/10...\n", ++sync_attempts);
    }

    if (!rmw_uros_epoch_synchronized())
    {
        Serial.println("时间同步失败，但继续执行...");
    }
    else
    {
        Serial.println("时间同步成功!");
    }

    // // 13. 开始执行器循环
    Serial.println("micro-ROS初始化完成，开始执行...");
    // 清除任务
    // vTaskDelete(NULL);
    rclc_executor_spin(&executor); // 进入执行器循环，处理订阅和定时器回调
}

// v=w*r
// r = v/w = 0.05/0.1 = 0.5 0.02/0.1 = 0.2 m
void setup()
{
    Serial.begin(115200);
    delay(2000);
#if COMM_MODE == COMM_MODE_UART
    // Serial2.begin(115200); // 没有指定引脚
    Serial2.begin(UART_BAUD_RATE, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
    Serial2.println("Serial2 测试：串口初始化成功！"); // 通过 Serial1 发送测试数据
    Serial2.flush();                                   // 确保数据发送完成
    delay(2000);
#elif COMM_MODE == COMM_MODE_WIFI
    WiFi.begin("s6607", "S6607s6607");
    Serial.print("Serial2 Serial2 Serial2");
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("WiFi connected");
#endif

    // 初始化电机驱动器
    Serial.println("Initializing motor driver...");
    motor.attachMotor(0, MOTOR1_PWM_A, MOTOR1_PWM_B);
    motor.attachMotor(1, MOTOR2_PWM_A, MOTOR2_PWM_B); // 将电机1连接到引脚12和引脚13
    // 初始化编码器 - 使用ESP32-S3支持的PCNT引脚
    Serial.println("Initializing encoders...");
    encoders[0].init(0, ENCODER1_A, ENCODER1_B); // Unit 0: GPIO1(A相), GPIO2(B相)
    encoders[1].init(1, ENCODER2_A, ENCODER2_B); // Unit 1: GPIO3(A相), GPIO4(B相)
    // 初始化PID控制器的参数
    pid_controller[0].update_pid(0.625, 0.125, 0.0);
    pid_controller[1].update_pid(0.625, 0.125, 0.0);
    pid_controller[0].out_limit(-100, 100);
    pid_controller[1].out_limit(-100, 100);
    // 初始化运动学参数
    kinematics.set_wheel_distance(175); // mm轮距
    kinematics.set_motor_param(0, 0.105805);
    kinematics.set_motor_param(1, 0.105805);
    // 测试下运动学逆解
    pid_controller[0].update_target(0);
    pid_controller[1].update_target(0);

    // 更新电机速度
    Serial.printf("Initialization complete.\n");
    // 创建一个任务运行 micro-ROS
    xTaskCreate(microros_task, "microros_task", 10240 * 16, NULL, 1, NULL);
}

uint8_t USART_RX_BUF[100]; // 接收缓冲区
uint16_t USART_RX_STA = 0; // 接收状态标记
uint8_t t = 0;             // 接收计数器
uint8_t rollL, rollH, pitchL, pitchH, yawL, yawH;
float Roll, Pitch, Yaw;

// 串口2中断处理函数
// void IRAM_ATTR onUart2Data() {
//     while(Serial2.available()) {
//         uint8_t res = Serial2.read();
//         USART_RX_BUF[t] = res;

//         if(USART_RX_BUF[0] == 0x55)  // 判断帧头
//         {
//             t++;
//             if(t >= 8) {  // 接收到足够的数据
//                 rollL = USART_RX_BUF[2];
//                 rollH = USART_RX_BUF[3];
//                 pitchL = USART_RX_BUF[4];
//                 pitchH = USART_RX_BUF[5];
//                 yawL = USART_RX_BUF[6];
//                 yawH = USART_RX_BUF[7];
//                 USART_RX_STA = 1;
//             }

//             if((t > 1) && (USART_RX_BUF[1] != 0x53)) {
//                 t = 0;  // 如果不是角度包，重新开始接收
//             }
//         }

//         if(t >= 11) {
//             t = 0;  // 接收完成，重新开始
//         }
//     }
// }

// void handle_imu_data(float *Yaw_) {
//     if (USART_RX_STA) { // 检查接收状态
//         // 提取数据并转换为角度
//         // *Roll_ = ((rollH << 8) | rollL) / 32768.0f * 180.0f; // 转换为角度
//         // *Pitch_ = ((pitchH << 8) | pitchL) / 32768.0f * 180.0f;
//         *Yaw_ = ((yawH << 8) | yawL) / 32768.0f * 180.0f;

//         // 将Yaw角度转换为[-180, 180]范围
//         if (*Yaw_ >= 180 && *Yaw_ <= 360) {
//             *Yaw_ -= 360;
//         }

//         // 重置接收状态
//         USART_RX_STA = 0;
//     }
// }

// 在loop函数中添加陀螺仪数据处理
void loop()
{
    // delay(3000);
    // motor.updateMotorSpeed(0,80);
    // motor.updateMotorSpeed(1,80);
    // delay(3000);
    // motor.updateMotorSpeed(0,-80);
    // motor.updateMotorSpeed(1,-80);
    // Serial.printf("OUT:left_speed=%f,right_speed=%f\n", 20, 20);

    msg_control.data = 1; // 设置信号值
    rcl_publish(&pub_control, &msg_control, NULL);


    delay(10);

    kinematics.update_motor_speed(millis(), encoders[0].getTicks(), encoders[1].getTicks()); // 记得调用更新电机速度函数
    motor.updateMotorSpeed(0, pid_controller[0].update(
                                  kinematics.get_motor_speed(0)));
    motor.updateMotorSpeed(1, pid_controller[1].update(kinematics.get_motor_speed(1)));
    // Serial.printf("speed1=%d,speed2=%d\n",kinematics.get_motor_speed(0),kinematics.get_motor_speed(1));
    // Serial.printf("x,y,yaw=%f,%f,%f\n", kinematics.get_odom().x, kinematics.get_odom().y, kinematics.get_odom().angle);

    // handle_imu_data(&Yaw);
}
