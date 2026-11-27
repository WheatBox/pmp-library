# Interfacing with Eigen {#eigen}

PMP points, normals and fixed-size matrices are GLM types. Include
`<pmp/eigen.h>` to copy values between GLM and Eigen.

Pass the destination GLM type to `pmp::from_eigen`. A vector accepts either
an Eigen row or a column with the same number of components.

\snippet eigen.cpp eigen-construction

`pmp::to_eigen` returns a fixed-size Eigen matrix or column vector with the
same scalar type. Specify a different scalar type to convert the components.

\snippet eigen.cpp eigen-cast
