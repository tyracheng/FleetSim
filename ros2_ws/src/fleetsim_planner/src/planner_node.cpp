// load the map once, offer a path service of type nav_msgs/srv/GetPlan, 
// and for each request convert the start and goal poses to grid cells, 
// call your astar, and convert the path back to poses.

#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp" // ROS2 library for C++
#include "nav_msgs/srv/get_plan.hpp" // lets a node ask a planner for a path from a start pose to a goal pose 
// ROS package that includes order slip, service request and response, srv that takes in (start, goal, tolerance) and outputs plan (a path) 
#include "geometry_msgs/msg/pose_stamped.hpp" // ROS package for describing space, motion, and physical relationships

#include "map_loader.h"
#include "routing.h"

class PlannerNode : public rclcpp::Node { // a planner (that plans paths) that is a node
    public:
        PlannerNode(): Node("planner_node"), map_(load_map("/fleetsim/maps/warehouse.map")) {
            service_ = create_service<nav_msgs::srv::GetPlan>(
                "plan_path", // name 
                std::bind( // callback 
                    &PlannerNode::handle_request, 
                    this, 
                    std::placeholders::_1, // empty slot for request
                    std::placeholders::_2 // empty slot for response 
                )
            ); 

            RCLCPP_INFO(get_logger(), "Map size %d x %d", map_.width(), map_.height()); // prints map size
        }

    private:
        void handle_request(
            const std::shared_ptr<nav_msgs::srv::GetPlan::Request> request,
            std::shared_ptr<nav_msgs::srv::GetPlan::Response> response) {
                int sx = static_cast<int>(request->start.pose.position.x);
                int sy = static_cast<int>(request->start.pose.position.y);
                Coords start(sx, sy);

                int gx = static_cast<int>(request->goal.pose.position.x);
                int gy = static_cast<int>(request->goal.pose.position.y);
                Coords goal(gx, gy);

                if (!map_.valid(sx, sy) || !map_.valid(gx, gy)) {
                    RCLCPP_WARN(get_logger(), "Coordinates are out of bounds!");
                    return; 
                }

                SearchResult route = astar(map_, start, goal);

                // converting all the coordinates in the path into something readable for other ROS programs 
                response->plan.header.frame_id = "map";
                // Note to self: PoseStamped pairs a 3D position and orientation (Pose) 
                // with a Header containing a timestamp and reference coordinate frame
                for (Coords c: route.path) {
                    geometry_msgs::msg::PoseStamped location;
                    location.header.frame_id = "map";
                    location.pose.position.x = c.x;
                    location.pose.position.y = c.y;
                    // location.pose.orientation.w = 1.0;
                    response->plan.poses.push_back(location);
                }

                RCLCPP_INFO(get_logger(), "Planned a path with %zu locations", route.path.size());

        }

        WarehouseMap map_;
        rclcpp::Service<nav_msgs::srv::GetPlan>::SharedPtr service_;

};

// start ROS, run the node, shut ROS down
int main(int argc, char** argv) { // number of words in that command line, array of those words
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PlannerNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;

}



