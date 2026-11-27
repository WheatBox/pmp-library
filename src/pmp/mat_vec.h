// Copyright 2011-2021 the Polygon Mesh Processing Library developers.
// Copyright 2001-2005 by Computer Graphics Group, RWTH Aachen
// SPDX-License-Identifier: MIT

#pragma once

#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_integer.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <cmath>
#include <concepts>
#include <istream>
#include <limits>
#include <ostream>
#include <type_traits>

#include "pmp/exceptions.h"

namespace pmp {

//! \addtogroup core
//! @{

// Mesh files and OpenGL vertex buffers both use tightly packed components.
template <typename T, glm::length_t N>
using Vector = glm::vec<N, T, glm::packed_highp>;

//! A GLM matrix with Rows rows and Cols columns, or a column vector.
template <typename T, glm::length_t Rows, glm::length_t Cols>
using Matrix = std::conditional_t<Cols == 1, Vector<T, Rows>,
                                  glm::mat<Cols, Rows, T, glm::packed_highp>>;

template <typename T>
using Mat2 = glm::mat<2, 2, T, glm::packed_highp>;

template <typename T>
using Mat3 = glm::mat<3, 3, T, glm::packed_highp>;

template <typename T>
using Mat4 = glm::mat<4, 4, T, glm::packed_highp>;

using vec2 = Vector<float, 2>;
using dvec2 = Vector<double, 2>;
using bvec2 = Vector<bool, 2>;
using ivec2 = Vector<int, 2>;
using uvec2 = Vector<unsigned int, 2>;

using vec3 = Vector<float, 3>;
using dvec3 = Vector<double, 3>;
using bvec3 = Vector<bool, 3>;
using ivec3 = Vector<int, 3>;
using uvec3 = Vector<unsigned int, 3>;

using vec4 = Vector<float, 4>;
using dvec4 = Vector<double, 4>;
using bvec4 = Vector<bool, 4>;
using ivec4 = Vector<int, 4>;
using uvec4 = Vector<unsigned int, 4>;

using mat2 = Mat2<float>;
using dmat2 = Mat2<double>;
using mat3 = Mat3<float>;
using dmat3 = Mat3<double>;
using mat4 = Mat4<float>;
using dmat4 = Mat4<double>;

using glm::cross;
using glm::determinant;
using glm::distance;
using glm::dot;
using glm::inverse;
using glm::max;
using glm::min;
using glm::transpose;

// GLM's geometric functions accept floating-point vectors. PMP also exposes
// integer vectors, whose products and sums use the component type.
template <std::integral T, glm::length_t N>
T dot(const Vector<T, N>& a, const Vector<T, N>& b)
{
    T sum(0);
    for (glm::length_t i = 0; i < N; ++i)
        sum += a[i] * b[i];
    return sum;
}

template <std::integral T>
Vector<T, 3> cross(const Vector<T, 3>& a, const Vector<T, 3>& b)
{
    return Vector<T, 3>(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                        a.x * b.y - a.y * b.x);
}

template <typename T, glm::length_t N>
T norm(const Vector<T, N>& v)
{
    if constexpr (std::integral<T>)
        return static_cast<T>(std::sqrt(pmp::dot(v, v)));
    else
        return glm::length(v);
}

template <std::integral T, glm::length_t N>
T distance(const Vector<T, N>& a, const Vector<T, N>& b)
{
    return norm(a - b);
}

template <typename T, glm::length_t N>
T sqrnorm(const Vector<T, N>& v)
{
    return pmp::dot(v, v);
}

template <glm::length_t C, glm::length_t R, typename T, glm::qualifier Q>
T sqrnorm(const glm::mat<C, R, T, Q>& m)
{
    T sum(0);
    for (glm::length_t c = 0; c < C; ++c)
        sum += pmp::dot(m[c], m[c]);
    return sum;
}

template <glm::length_t C, glm::length_t R, typename T, glm::qualifier Q>
T norm(const glm::mat<C, R, T, Q>& m)
{
    return std::sqrt(sqrnorm(m));
}

//! Normalize while preserving zero vectors in degenerate geometry.
template <typename V>
V safe_normalize(const V& v)
{
    using T = typename V::value_type;
    const T n = norm(v);
    constexpr T threshold =
        std::integral<T> ? T(0) : std::numeric_limits<T>::min();
    return n > threshold ? v * static_cast<T>(T(1) / n) : V(0);
}

template <typename T, glm::length_t N>
Vector<T, N> normalize(const Vector<T, N>& v)
{
    return safe_normalize(v);
}

template <glm::length_t C, glm::length_t R, typename T, glm::qualifier Q>
glm::mat<C, R, T, Q> normalize(const glm::mat<C, R, T, Q>& m)
{
    return safe_normalize(m);
}

template <typename T, glm::length_t N>
Vector<T, N> cmult(const Vector<T, N>& a, const Vector<T, N>& b)
{
    return a * b;
}

template <glm::length_t C, glm::length_t R, typename T, glm::qualifier Q>
glm::mat<C, R, T, Q> cmult(const glm::mat<C, R, T, Q>& a,
                           const glm::mat<C, R, T, Q>& b)
{
    return glm::matrixCompMult(a, b);
}

template <typename T>
Vector<T, 2> perp(const Vector<T, 2>& v)
{
    return Vector<T, 2>(-v.y, v.x);
}

template <glm::length_t C, glm::length_t R, typename T, glm::qualifier Q>
glm::mat<C, R, T, Q> min(const glm::mat<C, R, T, Q>& a,
                         const glm::mat<C, R, T, Q>& b)
{
    glm::mat<C, R, T, Q> result;
    for (glm::length_t c = 0; c < C; ++c)
        result[c] = glm::min(a[c], b[c]);
    return result;
}

template <glm::length_t C, glm::length_t R, typename T, glm::qualifier Q>
glm::mat<C, R, T, Q> max(const glm::mat<C, R, T, Q>& a,
                         const glm::mat<C, R, T, Q>& b)
{
    glm::mat<C, R, T, Q> result;
    for (glm::length_t c = 0; c < C; ++c)
        result[c] = glm::max(a[c], b[c]);
    return result;
}

//! Invert a 3x3 matrix, reporting singular systems to the caller.
template <typename T>
Mat3<T> checked_inverse(const Mat3<T>& m)
{
    const T det = glm::determinant(m);
    if (std::abs(det) < 1e-10 || std::isnan(det))
        throw SolverException("3x3 matrix not invertible");
    return glm::inverse(m);
}

template <typename T>
Mat3<T> inverse(const Mat3<T>& m)
{
    return checked_inverse(m);
}

//! OpenGL viewport matrix with parameters left, bottom, width, height
template <typename Scalar>
Mat4<Scalar> viewport_matrix(Scalar l, Scalar b, Scalar w, Scalar h)
{
    const Vector<Scalar, 3> s(w / 2, h / 2, Scalar(0.5));
    const Vector<Scalar, 3> offset(l + s.x, b + s.y, s.z);
    return glm::scale(glm::translate(Mat4<Scalar>(1), offset), s);
}

//! inverse of OpenGL viewport matrix with parameters left, bottom, width, height
//! \sa viewport_matrix
template <typename Scalar>
Mat4<Scalar> inverse_viewport_matrix(Scalar l, Scalar b, Scalar w, Scalar h)
{
    return glm::inverse(viewport_matrix(l, b, w, h));
}

//! OpenGL frustum matrix with parameters left, right, bottom, top, near, far
template <typename Scalar>
Mat4<Scalar> frustum_matrix(Scalar l, Scalar r, Scalar b, Scalar t, Scalar n,
                            Scalar f)
{
    return glm::frustumRH_NO(l, r, b, t, n, f);
}

//! inverse of OpenGL frustum matrix with parameters left, right, bottom, top, near, far
//! \sa frustum_matrix
template <typename Scalar>
Mat4<Scalar> inverse_frustum_matrix(Scalar l, Scalar r, Scalar b, Scalar t,
                                    Scalar n, Scalar f)
{
    return glm::inverse(frustum_matrix(l, r, b, t, n, f));
}

//! OpenGL perspective matrix with parameters field of view in y-direction,
//! aspect ratio, and distance of near and far planes
template <typename Scalar>
Mat4<Scalar> perspective_matrix(Scalar fovy, Scalar aspect, Scalar zNear,
                                Scalar zFar)
{
    return glm::perspectiveRH_NO(glm::radians(fovy), aspect, zNear, zFar);
}

//! inverse of perspective matrix
//! \sa perspective_matrix
template <typename Scalar>
Mat4<Scalar> inverse_perspective_matrix(Scalar fovy, Scalar aspect,
                                        Scalar zNear, Scalar zFar)
{
    return glm::inverse(perspective_matrix(fovy, aspect, zNear, zFar));
}

//! OpenGL orthogonal projection matrix with parameters left, right, bottom,
//! top, near, far
template <typename Scalar>
Mat4<Scalar> ortho_matrix(Scalar left, Scalar right, Scalar bottom, Scalar top,
                          Scalar zNear = -1, Scalar zFar = 1)
{
    return glm::orthoRH_NO(left, right, bottom, top, zNear, zFar);
}

//! OpenGL look-at camera matrix with parameters eye position, scene center, up-direction
template <typename Scalar>
Mat4<Scalar> look_at_matrix(const Vector<Scalar, 3>& eye,
                            const Vector<Scalar, 3>& center,
                            const Vector<Scalar, 3>& up)
{
    // A coincident eye/center or a parallel up vector has zero basis axes.
    const auto z = safe_normalize(eye - center);
    const auto x = safe_normalize(glm::cross(up, z));
    const auto y = safe_normalize(glm::cross(z, x));
    const auto basis = glm::transpose(Mat3<Scalar>(x, y, z));
    return glm::translate(Mat4<Scalar>(basis), -eye);
}

//! OpenGL matrix for translation by vector t
template <typename Scalar>
Mat4<Scalar> translation_matrix(const Vector<Scalar, 3>& t)
{
    return glm::translate(Mat4<Scalar>(1), t);
}

//! OpenGL matrix for scaling x/y/z by s
template <typename Scalar>
Mat4<Scalar> scaling_matrix(const Scalar s)
{
    return glm::scale(Mat4<Scalar>(1), Vector<Scalar, 3>(s));
}

//! OpenGL matrix for scaling x/y/z by the components of s
template <typename Scalar>
Mat4<Scalar> scaling_matrix(const Vector<Scalar, 3>& s)
{
    return glm::scale(Mat4<Scalar>(1), s);
}

//! OpenGL matrix for rotation around x-axis by given angle (in degrees)
template <typename Scalar>
Mat4<Scalar> rotation_matrix_x(Scalar angle)
{
    return glm::rotate(Mat4<Scalar>(1), glm::radians(angle),
                       Vector<Scalar, 3>(1, 0, 0));
}

//! OpenGL matrix for rotation around y-axis by given angle (in degrees)
template <typename Scalar>
Mat4<Scalar> rotation_matrix_y(Scalar angle)
{
    return glm::rotate(Mat4<Scalar>(1), glm::radians(angle),
                       Vector<Scalar, 3>(0, 1, 0));
}

//! OpenGL matrix for rotation around z-axis by given angle (in degrees)
template <typename Scalar>
Mat4<Scalar> rotation_matrix_z(Scalar angle)
{
    return glm::rotate(Mat4<Scalar>(1), glm::radians(angle),
                       Vector<Scalar, 3>(0, 0, 1));
}

//! OpenGL matrix for rotation around given axis by given angle (in degrees)
template <typename Scalar>
Mat4<Scalar> rotation_matrix(const Vector<Scalar, 3>& axis, Scalar angle)
{
    const auto radians = glm::radians(angle);
    if (norm(axis) <= std::numeric_limits<Scalar>::min())
        return scaling_matrix(std::cos(radians));
    return glm::rotate(Mat4<Scalar>(1), radians, axis);
}

//! OpenGL matrix for rotation specified by unit quaternion
template <typename Scalar>
Mat4<Scalar> rotation_matrix(const Vector<Scalar, 4>& quat)
{
    using Quaternion = glm::qua<Scalar, glm::packed_highp>;
    return glm::mat4_cast(Quaternion::wxyz(quat.w, quat.x, quat.y, quat.z));
}

//! return upper 3x3 matrix from given 4x4 matrix, corresponding to the
//! linear part of an affine transformation
template <typename Scalar>
Mat3<Scalar> linear_part(const Mat4<Scalar>& m)
{
    return Mat3<Scalar>(m);
}

//! projective transformation of 3D vector v by a 4x4 matrix m:
//! add 1 as 4th component of v, multiply m*v, divide by 4th component
template <typename Scalar>
Vector<Scalar, 3> projective_transform(const Mat4<Scalar>& m,
                                       const Vector<Scalar, 3>& v)
{
    const auto h = m * Vector<Scalar, 4>(v, 1);
    return Vector<Scalar, 3>(h) / h.w;
}

//! affine transformation of 3D vector v by a 4x4 matrix m:
//! add 1 as 4th component of v, multiply m*v, do NOT divide by 4th component
template <typename Scalar>
Vector<Scalar, 3> affine_transform(const Mat4<Scalar>& m,
                                   const Vector<Scalar, 3>& v)
{
    return Vector<Scalar, 3>(m * Vector<Scalar, 4>(v, 1));
}

//! linear transformation of 3D vector v by a 4x4 matrix m:
//! transform vector by upper-left 3x3 submatrix of m
template <typename Scalar>
Vector<Scalar, 3> linear_transform(const Mat4<Scalar>& m,
                                   const Vector<Scalar, 3>& v)
{
    return Mat3<Scalar>(m) * v;
}

//! Read the space-separated components of a vector from a stream
template <typename Scalar, glm::length_t N>
inline std::istream& operator>>(std::istream& is, Vector<Scalar, N>& vec)
{
    for (glm::length_t i = 0; i < N; ++i)
        is >> vec[i];
    return is;
}

//! output a vector by printing its space-separated components
template <typename Scalar, glm::length_t N>
inline std::ostream& operator<<(std::ostream& os, const Vector<Scalar, N>& vec)
{
    for (glm::length_t i = 0; i < N - 1; ++i)
        os << vec[i] << " ";
    os << vec[N - 1];
    return os;
}

//! output a matrix by printing its space-separated components
template <glm::length_t N, glm::length_t M, typename Scalar, glm::qualifier Q>
inline std::ostream& operator<<(std::ostream& os,
                                const glm::mat<N, M, Scalar, Q>& m)
{
    for (glm::length_t i = 0; i < M; ++i)
    {
        for (glm::length_t j = 0; j < N; ++j)
            os << m[j][i] << " ";
        os << '\n';
    }
    return os;
}

//! @}

} // namespace pmp
