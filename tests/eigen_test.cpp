// Copyright 2017-2021 the Polygon Mesh Processing Library developers.
// SPDX-License-Identifier: MIT

#include "gtest/gtest.h"

#include "pmp/eigen.h"
#include "pmp/types.h"

using namespace pmp;

TEST(EigenTest, convert_vector)
{
    const Eigen::Vector4i integers(1, 2, 3, 4);
    EXPECT_EQ(from_eigen<ivec4>(integers), ivec4(1, 2, 3, 4));

    Eigen::MatrixXd rows(2, 3);
    rows << 1, 2, 3, 4, 5, 6;
    const Point point = from_eigen<Point>(rows.row(1));
    EXPECT_EQ(point, Point(4, 5, 6));
    EXPECT_EQ(to_eigen<double>(point), Eigen::Vector3d(4, 5, 6));

    const glm::vec2 v(1.25f, 2.5f);
    static_assert(std::is_same_v<decltype(to_eigen(v)), Eigen::Vector2f>);
    EXPECT_EQ(to_eigen(v), Eigen::Vector2f(1.25f, 2.5f));
}

TEST(EigenTest, convert_matrix)
{
    // A non-square, asymmetric matrix distinguishes GLM's column-first
    // indexing from Eigen's (row, column) access.
    Eigen::MatrixXd source(2, 3);
    source << 1, 2, 3, 4, 5, 6;
    auto m = from_eigen<glm::mat3x2>(source);
    EXPECT_EQ(m[1], glm::vec2(2, 5));
    EXPECT_EQ(to_eigen<double>(m), source);
}

TEST(EigenTest, reject_incompatible_dimensions)
{
    Eigen::MatrixXd m = Eigen::MatrixXd::Zero(2, 2);
    EXPECT_THROW(from_eigen<mat3>(m), InvalidInputException);
    EXPECT_THROW(from_eigen<vec4>(m), InvalidInputException);
}

TEST(EigenTest, symmetric_eigendecomposition)
{
    const dmat3 m(dvec3(2, 1, 0), dvec3(1, 2, 0), dvec3(0, 0, -1));
    double l1, l2, l3;
    dvec3 v1, v2, v3;
    ASSERT_TRUE(symmetric_eigendecomposition(m, l1, l2, l3, v1, v2, v3));
    EXPECT_NEAR(l1, 3.0, 1e-12);
    EXPECT_NEAR(l2, 1.0, 1e-12);
    EXPECT_NEAR(l3, -1.0, 1e-12);
    EXPECT_LT(glm::length(m * v1 - l1 * v1), 1e-12);
    EXPECT_LT(glm::length(m * v2 - l2 * v2), 1e-12);
    EXPECT_LT(glm::length(m * v3 - l3 * v3), 1e-12);
    EXPECT_NEAR(glm::dot(glm::cross(v1, v2), v3), 1.0, 1e-12);
}
