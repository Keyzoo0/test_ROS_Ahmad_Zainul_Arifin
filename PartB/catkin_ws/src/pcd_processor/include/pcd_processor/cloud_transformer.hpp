#ifndef PCD_PROCESSOR_CLOUD_TRANSFORMER_HPP
#define PCD_PROCESSOR_CLOUD_TRANSFORMER_HPP

#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

namespace pcd_processor {

// Logika transformasi murni (tanpa ROS) agar mudah di-unit-test.
class CloudTransformer {
public:
  using Cloud = pcl::PointCloud<pcl::PointXYZ>;

  // Mengembalikan salinan `input` yang dirotasi `angle_deg` derajat
  // terhadap sumbu Y (mengikuti aturan tangan kanan).
  static Cloud::Ptr rotateAboutY(const Cloud::ConstPtr& input,
                                 double angle_deg);

  static double degToRad(double deg);
};

}  // namespace pcd_processor

#endif  // PCD_PROCESSOR_CLOUD_TRANSFORMER_HPP
