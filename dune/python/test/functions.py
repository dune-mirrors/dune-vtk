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

# write with default write and default data collector file
writer = dune.vtk.makeVtkWriter(grid, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("default")

# write as structured file
writer = dune.vtk.vtkStructuredGridWriter(grid, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("structured")

try:
  writer = dune.vtk.vtkStructuredGridWriter(grid, datacollector="lagrange")
except Exception:
  pass

# data-collector = default

writer = dune.vtk.vtkUnstructuredGridWriter(grid, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured")

# data-collector = celltype
writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="celltype", parametrization=dune.vtk.CellType.linear, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_celltype_linear")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="celltype", parametrization=dune.vtk.CellType.quadratic, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_celltype_quadratic")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="celltype", parametrization=dune.vtk.CellType.multiquadratic, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_celltype_multiquadratic")

try:
  writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="celltype", parametrization=dune.vtk.CellType.lagrange)
except Exception:
  pass

# data-collector = codim

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="codim", codim=0, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_codim_0")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="codim", codim=1, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_codim_1")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="codim", codim=2, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_codim_2")

# data-collector = continuous

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="continuous", format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_continuous")

# data-collector = discontinuous

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="discontinuous", format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_discontinuous")

# data-collector = disc-lagrange

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="disc-lagrange", order=1, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_disc-lagrange_1")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="disc-lagrange", order=2, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_disc-lagrange_2")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="disc-lagrange", order=3, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_disc-lagrange_3")

# data-collector = lagrange

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="lagrange", order=1, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_lagrange_1")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="lagrange", order=2, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_lagrange_2")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="lagrange", order=3, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_lagrange_3")

# data-collector = subdivision

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="subdivision", format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_subdivision")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="subdivision", intervals=1, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_subdivision_i1")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="subdivision", intervals=2, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_subdivision_i2")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="subdivision", subsampling=1, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_subdivision_l1")

writer = dune.vtk.vtkUnstructuredGridWriter(grid, datacollector="subdivision", subsampling=2, format=dune.vtk.FormatTypes.ascii)
writer.addPointData(f1, name="f1",  range=dune.vtk.RangeTypes.scalar)
writer.write("unstructured_subdivision_l2")