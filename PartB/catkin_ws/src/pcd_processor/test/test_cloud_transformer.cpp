#include <cmath>

#include <gtest/gtest.h>

#include "pcd_processor/cloud_transformer.hpp"

using pcd_processor::CloudTransformer;

namespace {

CloudTransformer::Cloud::Ptr makeCloud(
    const std::vector<pcl::PointXYZ>& points) {
  CloudTransformer::Cloud::Ptr cloud(new CloudTransformer::Cloud);
  for (const auto& p : points) cloud->push_back(p);
  return cloud;
}

constexpr float kTol = 1e-5f;

}  // namespace

TEST(CloudTransformer, DegToRad) {
  EXPECT_DOUBLE_EQ(CloudTransformer::degToRad(0.0), 0.0);
  EXPECT_DOUBLE_EQ(CloudTransformer::degToRad(180.0), M_PI);
  EXPECT_DOUBLE_EQ(CloudTransformer::degToRad(-90.0), -M_PI / 2.0);
}

TEST(CloudTransformer, ZeroRotationKeepsPoints) {
  auto cloud = makeCloud({{1.0f, 2.0f, 3.0f}});
  auto rotated = CloudTransformer::rotateAboutY(cloud, 0.0);
  ASSERT_EQ(rotated->size(), 1u);
  EXPECT_NEAR(rotated->points[0].x, 1.0f, kTol);
  EXPECT_NEAR(rotated->points[0].y, 2.0f, kTol);
  EXPECT_NEAR(rotated->points[0].z, 3.0f, kTol);
}

// Rotasi 90 derajat pada sumbu Y (aturan tangan kanan):
// (x, y, z) -> (z, y, -x), sehingga (1, 0, 0) -> (0, 0, -1).
TEST(CloudTransformer, NinetyDegreesAboutY) {
  auto cloud = makeCloud({{1.0f, 0.0f, 0.0f}});
  auto rotated = CloudTransformer::rotateAboutY(cloud, 90.0);
  ASSERT_EQ(rotated->size(), 1u);
  EXPECT_NEAR(rotated->points[0].x, 0.0f, kTol);
  EXPECT_NEAR(rotated->points[0].y, 0.0f, kTol);
  EXPECT_NEAR(rotated->points[0].z, -1.0f, kTol);
}

// Titik pada sumbu Y tidak berubah oleh rotasi terhadap sumbu Y.
TEST(CloudTransformer, PointOnAxisIsInvariant) {
  auto cloud = makeCloud({{0.0f, 5.0f, 0.0f}});
  auto rotated = CloudTransformer::rotateAboutY(cloud, 123.0);
  EXPECT_NEAR(rotated->points[0].x, 0.0f, kTol);
  EXPECT_NEAR(rotated->points[0].y, 5.0f, kTol);
  EXPECT_NEAR(rotated->points[0].z, 0.0f, kTol);
}

// Rotasi mempertahankan jarak titik ke titik asal (sifat rigid body).
TEST(CloudTransformer, PreservesNorm) {
  auto cloud = makeCloud({{1.5f, -2.0f, 4.0f}});
  auto rotated = CloudTransformer::rotateAboutY(cloud, 37.0);
  const auto& p = cloud->points[0];
  const auto& q = rotated->points[0];
  const float norm_in = std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
  const float norm_out = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z);
  EXPECT_NEAR(norm_in, norm_out, kTol);
}

// Rotasi 360 derajat mengembalikan titik ke posisi semula.
TEST(CloudTransformer, FullTurnReturnsToStart) {
  auto cloud = makeCloud({{1.0f, 2.0f, 3.0f}, {-4.0f, 0.5f, 2.0f}});
  auto rotated = CloudTransformer::rotateAboutY(cloud, 360.0);
  ASSERT_EQ(rotated->size(), cloud->size());
  for (std::size_t i = 0; i < cloud->size(); ++i) {
    EXPECT_NEAR(rotated->points[i].x, cloud->points[i].x, 1e-4f);
    EXPECT_NEAR(rotated->points[i].y, cloud->points[i].y, 1e-4f);
    EXPECT_NEAR(rotated->points[i].z, cloud->points[i].z, 1e-4f);
  }
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
