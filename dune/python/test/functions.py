# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

import numpy as np

import dune.grid
import dune.functions
import dune.vtk


# create a YaspGrid of the unit square
domain = dune.grid.cartesianDomain([0,0],[1,1],[4,4])
grid = dune.grid.yaspGrid(domain, dimgrid=2)

# create a nodal Lagrange FE basis of order 1 and order 2
basis1 = dune.functions.defaultGlobalBasis(grid, dune.functions.Lagrange(order=1))

# create a DOF vectors
N1 = len(basis1)
x1 = np.ndarray(N1)

# interpolate data
basis1.interpolate(x1, lambda x : np.linalg.norm(x-np.array([0.5,0.5]))-0.3)

# create a grid function
f1 = basis1.asFunction(x1)

writer = dune.vtk.vtkUnstructuredGridWriter(grid)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("test4")