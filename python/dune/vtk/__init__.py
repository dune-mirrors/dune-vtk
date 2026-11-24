# SPDX-FileCopyrightInfo: Copyright © DUNE Project contributors, see file LICENSE.md in module root
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception

import hashlib
from dune.generator.generator import SimpleGenerator

from ._vtk import *
from dune.grid import OutputType
from dune.grid.grid_generator import _writeVTKDispatcher as addDispatcher

_generator = SimpleGenerator("VtkWriter", "Dune::Vtk")

_allDataCollectors = {
  "celltype": {
    "type": lambda grid: "Dune::Vtk::CellTypeDataCollector<"+grid.cppTypeName+">",
    "includes": ["dune/vtk/datacollectors/celltypedatacollector.hh"]
    },
  "codim": {
    "type": lambda grid: "Dune::Vtk::CodimDataCollector<"+grid.cppTypeName+">",
    "includes": ["dune/vtk/datacollectors/codimdatacollector.hh"]
    },
  "continuous": {
    "type": lambda grid: "Dune::Vtk::ContinuousDataCollector<"+grid.cppTypeName+">",
    "includes": ["dune/vtk/datacollectors/continuousdatacollector.hh"]
    },
  "discontinuous": {
    "type": lambda grid: "Dune::Vtk::DiscontinuousDataCollector<"+grid.cppTypeName+">",
    "includes": ["dune/vtk/datacollectors/discontinuousdatacollector.hh"]
    },
  "disc-lagrange": {
    "type": lambda grid: "Dune::Vtk::LagrangeDataCollector<"+grid.cppTypeName+",-1>",
    "includes": ["dune/vtk/datacollectors/discontinuouslagrangedatacollector.hh"]
    },
  "lagrange": {
    "type": lambda grid: "Dune::Vtk::LagrangeDataCollector<"+grid.cppTypeName+",-1>",
    "includes": ["dune/vtk/datacollectors/lagrangedatacollector.hh"]
    },
  "structured": {
    "type": lambda grid: "Dune::Vtk::StructuredDataCollector<"+grid.cppTypeName+">",
    "includes": [
        "dune/vtk/datacollectors/structureddatacollector.hh",
        "dune/vtk/datacollectors/spdatacollector.hh",
        "dune/vtk/datacollectors/yaspdatacollector.hh"]
    },
  "subdivision": {
    "type": lambda grid: "Dune::Vtk::SubdivisionDataCollector<"+grid.cppTypeName+">",
    "includes": ["dune/vtk/datacollectors/subdivisiondatacollector.hh"]
    },
  }

_allWriters = {
  "unstructured":  {
    "type": lambda grid, dc: "Dune::Vtk::UnstructuredGridWriter<"+grid.cppTypeName+","+dc+">",
    "includes": ["dune/vtk/writers/unstructuredgridwriter.hh"]
    },
  "structured":  {
    "type": lambda grid, dc: "Dune::Vtk::StructuredGridWriter<"+grid.cppTypeName+","+dc+">",
    "includes": ["dune/vtk/writers/structuredgridwriter.hh"]
    },
  "rectilinear":  {
    "type": lambda grid, dc: "Dune::Vtk::RectilinearGridWriter<"+grid.cppTypeName+","+dc+">",
    "includes": ["dune/vtk/writers/rectilineargridwriter.hh"]
    },
  "imagedata":  {
    "type": lambda grid, dc: "Dune::Vtk::ImageDataWriter<"+grid.cppTypeName+","+dc+">",
    "includes": ["dune/vtk/writers/imagedatawriter.hh"]
    }
  }



"""create a VtkWriter for structured or unstructured grids

Args:
    grid:  Grid view to use for the vtk file
    writer:
        The file writer (["default"], "imagedata", "rectilinear", "structured", "unstructured")
    datacollector:
        Specify how to collect data from the grid. Must be one of ("celltype", "codim", "continuous", ["default"], "discontinuous", "disc-lagrange", "lagrange", "structured", "subdivision"). Note that a "structured" writer requires a "structured" datacollector.
    format:
        The format type to use in the writer (FormatTypes.ascii, [FormatTypes.binary], FormatTypes.compressed)
    datatype:
        The data type to use for floating point numbers ([DataTypes.Float32], DataTypes.Float64)
    headertype:
        The data type to use for integers in the header ([DataTypes.UInt32], DataTypes.UInt64)
    **kwargs:
        Arguments passed to the constructor of the data collector, see dataCollectorsExtraArgs()

Returns:
    vtkWriter: the constructed writer
"""
def makeVtkWriter(grid, writer="default", datacollector="default",
                  format = FormatTypes.binary,
                  datatype = DataTypes.Float32,
                  headertype = DataTypes.UInt32,
                  **kwargs      # additional ctor arguments for dataContainer or Writer
                  ):

    # If the writer is unstructured, use the CellTypeDataCollector,
    # otherwise use the type-dispatching structured data-collector
    def defaultDataCollector(writer):
        if writer == "unstructured":
            return "celltype"
        else:
            return "structured"

    # If the grid is a structured grid, e.g. YaspGrid, or SPGrid, use a structured-grid writer
    def defaultWriter(grid):
        if "YaspGrid" in grid.cppTypeName or "SPGrid" in grid.cppTypeName:
            return "rectilinear"
        else:
            return "unstructured"

    # Parse named arguments and collect the corresponding parameter for the data collector
    def dataCollectorsExtraArgs(collector,
                                parametrization=CellType.linear,    # for CellTypeDataCollector
                                codim=1,                            # for CodimDataCollector
                                order=2,                            # for [Discontinuous]LagrangeDataCollector
                                intervals=0,                        # for SubdivisionDataCollector
                                subsampling=0,
                                subdivision=Subdivision.refinement):
        if collector == "celltype":
            if parametrization == CellType.lagrange:
                raise Exception("Parametrization 'lagrange' not supported for data collector 'celltype'.")
            return (parametrization,)
        elif collector == "codim":
            return (codim,)
        elif collector == "lagrange" or collector == "disc-lagrange":
            return (order,)
        elif collector == "subdivision":
            return (intervals, subsampling, subdivision)
        else:
            return ()

    def load(includes, typeName):
        includes = includes + ["dune/python/vtk/writer.hh"]
        moduleName = "vtkwriter_" + hashlib.md5(typeName.encode('utf-8')).hexdigest()
        module = _generator.load(includes, typeName, moduleName)
        return module.VtkWriter


    writer = defaultWriter(grid) if writer == "default" else writer
    datacollector = defaultDataCollector(writer) if datacollector == "default" else datacollector

    # check for valid combination of writer and data-collector
    if writer in ("structured", "rectilinear", "imagedata"):
        if datacollector != "structured":
            raise Exception("VtkWriter for 'structured' grids require a 'structured' data-collector.")
    else:
        if datacollector == "structured":
            raise Exception("VtkWriter for 'unstructured' grids do not allow a 'structured'  data-collector.")

    w_includes = _allWriters[writer]["includes"]
    dc_includes = _allDataCollectors[datacollector]["includes"]
    dc_type = _allDataCollectors[datacollector]["type"](grid)
    w_type = _allWriters[writer]["type"](grid,dc_type)

    return load(w_includes + dc_includes + grid.cppIncludes , w_type )\
        (grid, format, datatype, headertype, *dataCollectorsExtraArgs(datacollector, **kwargs))


def vtkUnstructuredGridWriter(grid, **kwargs):
    return makeVtkWriter(grid, writer="unstructured", **kwargs)

def vtkStructuredGridWriter(grid, **kwargs):
    return makeVtkWriter(grid, writer="structured", **kwargs)


#######################################################

def writeVtk(grid, name,
              writer="default",
              datacollector="default",
              pointData=None, pointScalar=None,
              cellData=None,  cellScalar=None,
              number=None, write=True,
              format = FormatTypes.binary,
              datatype = DataTypes.Float32, headertype = DataTypes.UInt32,
              **kwargs      # additional ctor arguments for dataContainer or Writer
             ):
    writer = makeVtkWriter(grid,writer,datacollector,format,datatype,headertype,**kwargs)

    # method to extract the range dimension from a given grid function
    def rangeDimension(f):
        try: return len(f)
        except: pass
        try: return f.ufl_shape[0]
        except: pass
        try: return f.dimRange
        except: pass
        return None
    # reinterpret `functions` argument list as list of the form
    # return list with entries [f,{name,components}] or [f,{name}]
    def extract(functions, toScalar):
        ret = []
        if type(functions)==dict: # form name:function, or (name,components):function
            for k,v in functions.items():
                if type(k) == str:
                    ret += [ [v,{"name":k}] ]
                else: # name component pair assumed
                    ret += [ [v,{"name":k[0], "components":k[1]}] ]
        elif type(functions)==list: # each entry is a function with a 'name'
                                    # and possibly a 'components' attribute
            for v in functions:
                try:
                    ret += [ [v,{"name":v.name, "components":v.components}] ]
                except AttributeError:
                    ret += [ [v,{"name":v.name}] ]
        if toScalar: # convert scalar functions with multiply components
            scalarRet = []
            for r in ret:
                # can we extract range dimension from a grid function?
                dimR = rangeDimension(r[0])
                comp = r[1].get("components",range(dimR))
                if dimR is None or len(comp)==1:
                     scalarRet += [ [ r[0], {"name":r[1]["name"],
                                             "components":comp} ] ]
                else:
                    for i, c in enumerate(comp):
                        scalarRet += [ [ r[0], {"name":r[1]["name"]+"_"+str(i),
                                                "components":[c]} ] ]
            return scalarRet
        else:
            return ret
    # call the actual `add` method on the writer here other packages can
    # add dispatch method to convert `f` into a `Vtk::GridFunction`, i.e., a
    # ufl expression.
    def addDefault(addMethod, f, **kwargs):
        try:
            addMethod(f,**kwargs)
            return
        except TypeError:
            pass
        for dispatch in addDispatcher:
            func = dispatch(grid,f)
            if func is not None:
                addMethod(func,**kwargs)
                return
        raise AttributeError("Couldn't find a way to add function "+str(f)+
                             " of type "+str(type(f))+" to the VtkWriter")

    # add all the functions provided as arguments to the writer
    for f in extract(pointData, toScalar=False):
        addDefault( writer.addPointData, f[0], **f[1], range=RangeTypes.auto)
    for f in extract(pointScalar, toScalar=True):
        addDefault( writer.addPointData, f[0], **f[1], range=RangeTypes.scalar)
    for f in extract(cellData,False):
        addDefault( writer.addCellData,  f[0], **f[1], range=RangeTypes.vector)
    for f in extract(cellScalar,True):
        addDefault( writer.addCellData,  f[0], **f[1], range=RangeTypes.scalar)

    # the class is returned. It doesn't allow for adding additional data
    # since after the first `write` this doesn't make sense. The name is
    # fixed by the provided argument and in addition a consecutive number
    # is added for each execution of __call__.
    class _Writer:
        def __init__(self,writer,name,number):
            self.writer = writer
            self.name = name
            self.number = number
        def __call__(self):
            if self.number is None:
                self.writer.write(self.name)
            else:
                self.writer.write(self.name,self.number)
                self.number += 1
    _writer = _Writer(writer,name,number)
    if write:
        _writer()
    return _writer

# deprecated("Use writeVtk instead.")
def vtkWriter(grid, name,
              collector="default",
              pointData=None, pointScalar=None,
              cellData=None,  cellScalar=None,
              number=None, write=True,
              format = FormatTypes.binary,
              datatype = DataTypes.Float32, headertype = DataTypes.UInt32,
              **kwargs      # additional ctor arguments for dataContainer or Writer
             ):
    writeVtk(grid,name,"unstructured",collector,pointData,pointScalar,cellData,cellScalar,number,write,format,datatype,headertype,**kwargs)

#######################################################