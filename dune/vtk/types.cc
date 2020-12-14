#include "types.hh"

#include <iostream>
#include <map>

#include <dune/common/exceptions.hh>

namespace Dune {
namespace Vtk {

std::string to_string (FormatTypes type)
{
  switch (type) {
    case ASCII:      return "ascii";
    case BINARY:     return "binary";
    case COMPRESSED: return "compressed";
    case APPENDED:   return "appended";
    default:
      DUNE_THROW(RangeError, "FormatType not found.");
      std::abort();
  }
}

FormatTypes formatTypeOf (Dune::VTK::OutputType o)
{
  switch (o) {
    case Dune::VTK::ascii:          return Vtk::ASCII;
 // case Dune::VTK::base64:         return Vtk::BASE64;
    case Dune::VTK::appendedraw:    return Vtk::BINARY;
 // case Dune::VTK::appendedbase64: return Vtk::APPENDED_BASE64;
 // case Dune::VTK::binarycompressed:   return Vtk::COMPRESSED;
 // case Dune::VTK::compressedappended: return Vtk::APPENDED_COMPRESSED;
    default:
      DUNE_THROW(RangeError, "OutputType not supported.");
      std::abort();
  }
}


std::string to_string (DataTypes type)
{
  switch (type) {
    case INT8:    return "Int8";
    case UINT8:   return "UInt8";
    case INT16:   return "Int16";
    case UINT16:  return "UInt16";
    case INT32:   return "Int32";
    case UINT32:  return "UInt32";
    case INT64:   return "Int64";
    case UINT64:  return "UInt64";
    case FLOAT32: return "Float32";
    case FLOAT64: return "Float64";
    default:
      DUNE_THROW(RangeError, "DataType not found.");
      std::abort();
  }
}

Vtk::DataTypes dataTypeOf (Dune::VTK::Precision p)
{
  switch (p) {
    case Dune::VTK::Precision::int32:    return Vtk::INT32;
    case Dune::VTK::Precision::uint8:    return Vtk::UINT8;
    case Dune::VTK::Precision::uint32:   return Vtk::UINT32;
    case Dune::VTK::Precision::float32:  return Vtk::FLOAT32;
    case Dune::VTK::Precision::float64:  return Vtk::FLOAT64;
    default:
      DUNE_THROW(RangeError, "Precision not supported.");
      std::abort();
  }
}

Vtk::DataTypes dataTypeOf (std::string s)
{
  static const std::map<std::string, Vtk::DataTypes> to_datatype{
    {"Int8",    INT8},
    {"UInt8",   UINT8},
    {"Int16",   INT16},
    {"UInt16",  UINT16},
    {"Int32",   INT32},
    {"UInt32",  UINT32},
    {"Int64",   INT64},
    {"UInt64",  UINT64},
    {"Float32", FLOAT32},
    {"Float64", FLOAT64}
  };
  auto it = to_datatype.find(s);
  return it != to_datatype.end() ? it->second : Vtk::UNKNOWN;
}


std::string to_string (CompressorTypes type)
{
  switch (type) {
    case ZLIB: return "vtkZLibDataCompressor";
    case LZ4:  return "vtkLZ4DataCompressor";
    case LZMA: return "vtkLZMADataCompressor";
    default:
      DUNE_THROW(RangeError, "CompressorTypes not found.");
      std::abort();
  }
}


GeometryType to_geometry (std::uint8_t cell)
{
  switch (cell) {
    case VERTEX:     return GeometryTypes::vertex;
    case LINE:       return GeometryTypes::line;
    case TRIANGLE:   return GeometryTypes::triangle;
    case QUAD:       return GeometryTypes::quadrilateral;
    case TETRA:      return GeometryTypes::tetrahedron;
    case HEXAHEDRON: return GeometryTypes::hexahedron;
    case WEDGE:      return GeometryTypes::prism;
    case PYRAMID:    return GeometryTypes::pyramid;

    // Quadratic VTK cell types
    case QUADRATIC_EDGE:        return GeometryTypes::line;
    case QUADRATIC_TRIANGLE:    return GeometryTypes::triangle;
    case QUADRATIC_QUAD:        return GeometryTypes::quadrilateral;
    case QUADRATIC_TETRA:       return GeometryTypes::tetrahedron;
    case QUADRATIC_HEXAHEDRON:  return GeometryTypes::hexahedron;

    // Arbitrary order Lagrange elements
    case LAGRANGE_CURVE:        return GeometryTypes::line;
    case LAGRANGE_TRIANGLE:     return GeometryTypes::triangle;
    case LAGRANGE_QUADRILATERAL:return GeometryTypes::quadrilateral;
    case LAGRANGE_TETRAHEDRON:  return GeometryTypes::tetrahedron;
    case LAGRANGE_HEXAHEDRON:   return GeometryTypes::hexahedron;
    case LAGRANGE_WEDGE:        return GeometryTypes::prism;
    default:
      DUNE_THROW(RangeError, "CellType does not map to GeometryType.");
      std::abort();
  }
}


CellType::CellType (GeometryType const& t, CellParametrization parametrization)
  : noPermutation_(true)
{
  if (parametrization == LINEAR) {
    if (t.isVertex()) {
      type_ = VERTEX;
      permutation_ = {0};
    }
    else if (t.isLine()) {
      type_ = LINE;
      permutation_ = {0,1};
    }
    else if (t.isTriangle()) {
      type_ = TRIANGLE;
      permutation_ = {0,1,2};
    }
    else if (t.isQuadrilateral()) {
      type_ = QUAD;
      permutation_ = {0,1,3,2};
      noPermutation_ = false;
    }
    else if (t.isTetrahedron()) {
      type_ = TETRA;
      permutation_ = {0,1,2,3};
    }
    else if (t.isHexahedron()) {
      type_ = HEXAHEDRON;
      permutation_ = {0,1,3,2,4,5,7,6};
      noPermutation_ = false;
    }
    else if (t.isPrism()) {
      type_ = WEDGE;
      permutation_ = {0,2,1,3,5,4};
      noPermutation_ = false;
    }
    else if (t.isPyramid()) {
      type_ = PYRAMID;
      permutation_ = {0,1,3,2,4};
      noPermutation_ = false;
    }
    else if (t.isNone() && t.dim() == 1) {
      type_ = LINE;
      permutation_ = {0,1};
    }
    else if (t.isNone() && t.dim() == 2) {
      type_ = POLYGON;
      permutation_ = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19};
    }
    else {
      std::cerr << "Geometry Type not supported by VTK!\n";
      std::abort();
    }
  } else if (parametrization == QUADRATIC) {
    if (t.isLine()) {
      type_ = QUADRATIC_EDGE;
      permutation_ = {0,1, 0};
    }
    else if (t.isTriangle()) {
      type_ = QUADRATIC_TRIANGLE;
      permutation_ = {0,1,2, 0,2,1};
      noPermutation_ = false;
    }
    else if (t.isQuadrilateral()) {
      type_ = QUADRATIC_QUAD;
      permutation_ = {0,1,3,2, 2,1,3,0};
      noPermutation_ = false;
    }
    else if (t.isTetrahedron()) {
      type_ = QUADRATIC_TETRA;
      permutation_ = {0,1,2,3, 0,2,1,3,4,5};
      noPermutation_ = false;
    }
    else if (t.isHexahedron()) {
      type_ = QUADRATIC_HEXAHEDRON;
      permutation_ = {0,1,3,2,4,5,7,6, 6,5,7,4,10,9,11,8,0,1,3,2};
      noPermutation_ = false;
    }
    else {
      std::cerr << "Geometry Type not supported by VTK!\n";
      std::abort();
    }
  } else if (parametrization == LAGRANGE) {
    if (t.isLine()) {
      type_ = LAGRANGE_CURVE;
    }
    else if (t.isTriangle()) {
      type_ = LAGRANGE_TRIANGLE;
    }
    else if (t.isQuadrilateral()) {
      type_ = LAGRANGE_QUADRILATERAL;
    }
    else if (t.isTetrahedron()) {
      type_ = LAGRANGE_TETRAHEDRON;
    }
    else if (t.isHexahedron()) {
      type_ = LAGRANGE_HEXAHEDRON;
    }
    else if (t.isPrism()) {
      type_ = LAGRANGE_WEDGE;
    }
    else if (t.isPyramid()) {
      type_ = LAGRANGE_PYRAMID;
    }
    else {
      std::cerr << "Geometry Type not supported by VTK!\n";
      std::abort();
    }
  }
}

} } // end namespace Dune::Vtk
