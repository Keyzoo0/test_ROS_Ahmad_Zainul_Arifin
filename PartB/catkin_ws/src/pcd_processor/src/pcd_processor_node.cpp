// Node utama pcd_processor.
//
// 1. Memuat file .pcd (param ~pcd_file) lalu mem-publish-nya sebagai
//    sensor_msgs/PointCloud2 agar dapat dilihat di RViz.
// 2. Merotasi point cloud terhadap sumbu Y. Sudut diambil dari
//    dynamic_reconfigure (angle_y_deg) sehingga dapat diubah saat
//    program berjalan tanpa restart.
// 3. Service ~save_pcd menyimpan point cloud hasil rotasi ke file
//    .pcd baru.

#include <mutex>
#include <string>

#include <dynamic_reconfigure/server.h>
#include <pcl/io/pcd_io.h>
#include <pcl_conversions/pcl_conversions.h>
#include <ros/ros.h>
#include <sensor_msgs/PointCloud2.h>

#include "pcd_processor/RotationConfig.h"
#include "pcd_processor/SavePcd.h"
#include "pcd_processor/cloud_transformer.hpp"

namespace pcd_processor {

class PcdProcessorNode {
public:
  PcdProcessorNode(ros::NodeHandle& nh, ros::NodeHandle& pnh)
      : original_cloud_(new CloudTransformer::Cloud),
        rotated_cloud_(new CloudTransformer::Cloud) {
    pnh.param<std::string>("pcd_file", pcd_file_, "");
    pnh.param<std::string>("frame_id", frame_id_, "map");
    pnh.param<double>("publish_rate", publish_rate_, 2.0);

    if (pcd_file_.empty()) {
      throw std::runtime_error("Parameter ~pcd_file belum diisi.");
    }
    if (pcl::io::loadPCDFile<pcl::PointXYZ>(pcd_file_, *original_cloud_) < 0) {
      throw std::runtime_error("Gagal memuat file PCD: " + pcd_file_);
    }
    ROS_INFO("Berhasil memuat %zu titik dari %s", original_cloud_->size(),
             pcd_file_.c_str());
    *rotated_cloud_ = *original_cloud_;

    cloud_pub_ = nh.advertise<sensor_msgs::PointCloud2>("cloud", 1, true);
    save_srv_ =
        pnh.advertiseService("save_pcd", &PcdProcessorNode::onSavePcd, this);

    // Callback langsung dipanggil sekali oleh server dengan nilai awal.
    reconfigure_server_.setCallback(
        [this](RotationConfig& config, uint32_t) { onReconfigure(config); });

    publish_timer_ = nh.createTimer(ros::Duration(1.0 / publish_rate_),
                                    &PcdProcessorNode::onPublishTimer, this);
  }

private:
  void onReconfigure(const RotationConfig& config) {
    std::lock_guard<std::mutex> lock(mutex_);
    angle_y_deg_ = config.angle_y_deg;
    rotated_cloud_ = CloudTransformer::rotateAboutY(original_cloud_,
                                                    angle_y_deg_);
    ROS_INFO("Sudut rotasi sumbu Y diubah menjadi %.2f derajat", angle_y_deg_);
  }

  void onPublishTimer(const ros::TimerEvent&) {
    sensor_msgs::PointCloud2 msg;
    {
      std::lock_guard<std::mutex> lock(mutex_);
      pcl::toROSMsg(*rotated_cloud_, msg);
    }
    msg.header.frame_id = frame_id_;
    msg.header.stamp = ros::Time::now();
    cloud_pub_.publish(msg);
  }

  bool onSavePcd(SavePcd::Request& req, SavePcd::Response& res) {
    std::string path = req.file_path;
    if (path.empty()) {
      const std::size_t dot = pcd_file_.rfind(".pcd");
      path = pcd_file_.substr(0, dot) + "_rotated.pcd";
    }

    std::lock_guard<std::mutex> lock(mutex_);
    if (pcl::io::savePCDFileASCII(path, *rotated_cloud_) < 0) {
      res.success = false;
      res.message = "Gagal menyimpan ke " + path;
    } else {
      res.success = true;
      res.message = "Point cloud (rotasi Y " + std::to_string(angle_y_deg_) +
                    " derajat, " + std::to_string(rotated_cloud_->size()) +
                    " titik) tersimpan di " + path;
    }
    ROS_INFO("%s", res.message.c_str());
    return true;
  }

  std::string pcd_file_;
  std::string frame_id_;
  double publish_rate_{2.0};
  double angle_y_deg_{0.0};

  CloudTransformer::Cloud::Ptr original_cloud_;
  CloudTransformer::Cloud::Ptr rotated_cloud_;
  std::mutex mutex_;

  ros::Publisher cloud_pub_;
  ros::ServiceServer save_srv_;
  ros::Timer publish_timer_;
  dynamic_reconfigure::Server<RotationConfig> reconfigure_server_;
};

}  // namespace pcd_processor

int main(int argc, char** argv) {
  ros::init(argc, argv, "pcd_processor");
  ros::NodeHandle nh;
  ros::NodeHandle pnh("~");

  try {
    pcd_processor::PcdProcessorNode node(nh, pnh);
    ros::spin();
  } catch (const std::exception& e) {
    ROS_FATAL("%s", e.what());
    return 1;
  }
  return 0;
}
