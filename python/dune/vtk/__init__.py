import hashlib
from dune.generator.generator import SimpleGenerator

from ._vtk import *

generator = SimpleGenerator("VtkWriter", "Dune::Vtk")

def load(includes, typeName, *args):
    includes += ["dune/python/vtk/writer.hh"]
    moduleName = "vtkwriter_" + hashlib.md5(typeName.encode('utf-8')).hexdigest()
    module = generator.load(includes, typeName, moduleName, *args)
    return module

def vtkUnstructuredGridWriter(grid):
    """create a VtkWriter for higher order lagrange elements

    Args:
        grid:  grid view to use for the vtk file

    Returns:
        vtkWriter: the constructed writer
    """

    typeName = "Dune::VtkUnstructuredGridWriter<" + grid._typeName + ">"
    includes = grid._includes + ["dune/vtk/writers/vtkunstructuredgridwriter.hh"]

    Writer = load(includes, typeName).VtkWriter
    return Writer(grid)
