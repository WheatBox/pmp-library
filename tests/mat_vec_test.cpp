// SPDX-License-Identifier: MIT

#include "gtest/gtest.h"

#include "pmp/types.h"

using namespace pmp;

static_assert(std::is_same_v<Point, glm::vec<3, Scalar, glm::packed_highp>>);
static_assert(std::is_same_v<Normal, Point> && std::is_same_v<Color, Point>);
static_assert(std::is_same_v<TexCoord, glm::vec<2, Scalar, glm::packed_highp>>);
static_assert(sizeof(Point) == 3 * sizeof(Scalar));
static_assert(sizeof(TexCoord) == 2 * sizeof(Scalar));

TEST(MatVecTest, integer_vectors)
{
    const ivec3 a(3, 4, 0), b(0, 1, 0);
    EXPECT_EQ(dot(a, b), 4);
    EXPECT_EQ(cross(a, b), ivec3(0, 0, 3));
    EXPECT_EQ(sqrnorm(a), 25);
    EXPECT_EQ(distance(a, ivec3(0)), 5);
}

TEST(MatVecTest, opengl_projection)
{
    // An off-center frustum catches transposed translation terms. OpenGL
    // maps the near and far planes to NDC depths -1 and +1.
    const auto projection = frustum_matrix(-2.0, 4.0, -1.0, 3.0, 2.0, 8.0);
    const auto viewport = viewport_matrix(10.0, 20.0, 100.0, 60.0);
    const auto screen = viewport * projection;
    EXPECT_LT(glm::distance(projective_transform(screen, dvec3(-2, -1, -2)),
                            dvec3(10, 20, 0)),
              1e-12);
    EXPECT_LT(glm::distance(projective_transform(screen, dvec3(16, 12, -8)),
                            dvec3(110, 80, 1)),
              1e-12);
}

TEST(MatVecTest, rotate_then_translate)
{
    const auto transform =
        translation_matrix(dvec3(2, 3, 4)) * rotation_matrix_z(90.0);
    const dvec3 x_axis(1, 0, 0);
    EXPECT_LT(
        glm::distance(affine_transform(transform, x_axis), dvec3(2, 4, 4)),
        1e-12);
    EXPECT_LT(
        glm::distance(linear_transform(transform, x_axis), dvec3(0, 1, 0)),
        1e-12);
}

TEST(MatVecTest, degenerate_geometry)
{
    EXPECT_EQ(safe_normalize(Point(0)), Point(0));
    EXPECT_THROW(checked_inverse(mat3(0)), SolverException);
    EXPECT_EQ(look_at_matrix(vec3(0), vec3(0), vec3(0, 1, 0)) * vec4(1),
              vec4(0, 0, 0, 1));
    EXPECT_EQ(rotation_matrix(vec3(0), 0.0f), mat4(1));
}
