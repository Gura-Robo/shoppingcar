import numpy as np
import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32
from geometry_msgs.msg import PoseStamped
from nav2_simple_commander.robot_navigator import BasicNavigator

class NavigationController(Node):
    def __init__(self):
        super().__init__('navigation_controller')
        
        # 区域到坐标的映射表（根据实际地图配置）
        self.zone_coordinates = {
            1: (0.5, 0.5, 0.0),
            2: (1.2, 2.3, 1.57),
            3: (3.0, 1.5, 0.0),
            # 添加更多区域映射...
        }
        
        # 创建订阅者
        self.subscription = self.create_subscription(
            Int32,
            '/fishbot_control_signal_pub',
            self.control_callback,
            10)
        
        # 初始化导航器
        self.navigator = BasicNavigator()
        
    def control_callback(self, msg):
        zone_id = msg.data
        self.get_logger().info(f'收到区域指令: {zone_id}')
        
        if zone_id in self.zone_coordinates:
            target_pose = self.create_pose_stamped(*self.zone_coordinates[zone_id])
            self.start_navigation(target_pose)
        else:
            self.get_logger().warn(f'未知区域ID: {zone_id}')

    def create_pose_stamped(self, x, y, theta):
        pose = PoseStamped()
        pose.header.frame_id = 'map'
        pose.header.stamp = self.get_clock().now().to_msg()
        pose.pose.position.x = x
        pose.pose.position.y = y
        pose.pose.orientation.z = np.sin(theta / 2)
        pose.pose.orientation.w = np.cos(theta / 2)
        return pose

    def start_navigation(self, target_pose):
        # 等待导航系统准备就绪
        self.navigator.waitUntilNav2Active()
        
        # 设置目标点
        self.navigator.goToPose(target_pose)
        
        # 检查导航结果
        while not self.navigator.isTaskComplete():
            feedback = self.navigator.getFeedback()
            self.get_logger().info(f'剩余距离: {feedback.distance_remaining:.2f} 米')

        result = self.navigator.getResult()
        if result == BasicNavigator.Result.SUCCEEDED:
            self.get_logger().info('导航成功!')
        else:
            self.get_logger().error('导航失败!')

def main(args=None):
    rclpy.init(args=args)
    controller = NavigationController()
    rclpy.spin(controller)
    controller.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
