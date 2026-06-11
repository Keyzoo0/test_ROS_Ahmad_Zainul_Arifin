#include "pcd_processor/cloud_transformer.hpp"

#include <cmath>

#include <Eigen/Geometry>
#include <pcl/common/transforms.h>

namespace pcd_processor {

double CloudTransformer::degToRad(double deg) {
  return deg * M_PI / 180.0;
}

CloudTransformer::Cloud::Ptr CloudTransformer::rotateAboutY(
    const Cloud::ConstPtr& input, double angle_deg) {
  const float angle_rad = static_cast<float>(degToRad(angle_deg));
  Eigen::Affine3f transform = Eigen::Affine3f::Identity();
  transform.rotate(Eigen::AngleAxisf(angle_rad, Eigen::Vector3f::UnitY()));

  Cloud::Ptr output(new Cloud);
  pcl::transformPointCloud(*input, *output, transform);
  return output;
}

}  // namespace pcd_processor
