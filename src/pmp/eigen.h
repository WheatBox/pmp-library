// SPDX-License-Identifier: MIT

#pragma once

#include <Eigen/Eigenvalues>
#include <glm/glm.hpp>

#include <type_traits>

#include "pmp/exceptions.h"

namespace pmp {

//! Copy an Eigen matrix or vector expression into a fixed-size GLM type.
//! Both row and column vectors can be converted to GLM vectors.
template <class Target, class Derived>
Target from_eigen(const Eigen::MatrixBase<Derived>& source)
{
    using T = typename Target::value_type;
    Target result;
    if constexpr (requires { typename Target::col_type; })
    {
        constexpr auto rows = Target::col_type::length();
        constexpr auto cols = Target::length();
        if (source.rows() != rows || source.cols() != cols)
            throw InvalidInputException("Eigen matrix dimensions do not match");
        for (int col = 0; col < cols; ++col)
            for (int row = 0; row < rows; ++row)
                result[col][row] = static_cast<T>(source(row, col));
    }
    else
    {
        constexpr auto size = Target::length();
        if (source.rows() == 1 && source.cols() == size)
            for (int i = 0; i < size; ++i)
                result[i] = static_cast<T>(source(0, i));
        else if (source.rows() == size && source.cols() == 1)
            for (int i = 0; i < size; ++i)
                result[i] = static_cast<T>(source(i, 0));
        else
            throw InvalidInputException("Eigen vector dimensions do not match");
    }
    return result;
}

//! Copy a GLM vector to an Eigen column vector, optionally changing its scalar type.
template <typename Out = void, glm::length_t N, typename T, glm::qualifier Q>
auto to_eigen(const glm::vec<N, T, Q>& source)
{
    using ResultScalar = std::conditional_t<std::is_void_v<Out>, T, Out>;
    Eigen::Matrix<ResultScalar, N, 1> result;
    for (int i = 0; i < N; ++i)
        result(i) = static_cast<ResultScalar>(source[i]);
    return result;
}

//! Copy a GLM matrix to Eigen, optionally changing its scalar type.
template <typename Out = void, glm::length_t C, glm::length_t R, typename T,
          glm::qualifier Q>
auto to_eigen(const glm::mat<C, R, T, Q>& source)
{
    using ResultScalar = std::conditional_t<std::is_void_v<Out>, T, Out>;
    Eigen::Matrix<ResultScalar, R, C> result;
    for (int col = 0; col < C; ++col)
        for (int row = 0; row < R; ++row)
            result(row, col) = static_cast<ResultScalar>(source[col][row]);
    return result;
}

//! Compute eigenvalues in descending order with a right-handed eigenvector basis.
template <typename T, glm::qualifier Q>
bool symmetric_eigendecomposition(const glm::mat<3, 3, T, Q>& m, T& eval1,
                                  T& eval2, T& eval3, glm::vec<3, T, Q>& evec1,
                                  glm::vec<3, T, Q>& evec2,
                                  glm::vec<3, T, Q>& evec3)
{
    Eigen::SelfAdjointEigenSolver<Eigen::Matrix<T, 3, 3>> solver(to_eigen(m));
    if (solver.info() != Eigen::Success)
        return false;

    eval1 = solver.eigenvalues()[2];
    eval2 = solver.eigenvalues()[1];
    eval3 = solver.eigenvalues()[0];
    evec1 = from_eigen<glm::vec<3, T, Q>>(solver.eigenvectors().col(2));
    evec2 = from_eigen<glm::vec<3, T, Q>>(solver.eigenvectors().col(1));
    evec3 = glm::normalize(glm::cross(evec1, evec2));
    return true;
}

} // namespace pmp
