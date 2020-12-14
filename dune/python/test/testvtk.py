import math
from dune.grid import structuredGrid, gridFunction
from dune.vtk import vtkUnstructuredGridWriter
grid = structuredGrid([0,0],[1,1],[10,10])

def test1(writer):
    @gridFunction(grid)
    def f(x):
        return x[0]*x[1]
    writer.addPointData(f)
    del f

def test2(writer):
    @gridFunction(grid)
    def g(x):
        return [math.sin(2*math.pi*x[0]*x[1]), x[0]*x[1]]
    writer.addPointData(g)
    del g

writer1 = vtkUnstructuredGridWriter(grid)
test1(writer1)
writer1.write("test1")
writer2 = vtkUnstructuredGridWriter(grid)
test2(writer2)
writer2.write("test2")
# fails since 'name' is missing on grid function
writer = vtkUnstructuredGridWriter(grid)
test1(writer)
test2(writer)
writer.write("test")
