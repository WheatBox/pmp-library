// Copyright 2023 the Polygon Mesh Processing Library developers.
// SPDX-License-Identifier: MIT

#include <pmp/eigen.h>
#include <pmp/types.h>

int main()
{
    //! [eigen-construction]
    Eigen::Vector3d eigen_vector(1.0, 2.0, 3.0);
    auto point = pmp::from_eigen<pmp::Point>(eigen_vector);
    //! [eigen-construction]

    //! [eigen-cast]
    auto double_vector = pmp::to_eigen<double>(point);
    //! [eigen-cast]
    (void)double_vector;
}
