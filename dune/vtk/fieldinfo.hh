#pragma once

#include <dune/vtk/types.hh>

namespace Dune
{
  namespace Vtk
  {
    struct FieldInfo
    {
      /// Name of the data field
      std::string name;

      /// Number of components
      int size = 1;

      /// Shape of the stored range
      Vtk::RangeTypes shape = Vtk::RangeTypes::AUTO;

      /// Data-type of the components
      Vtk::DataTypes precision = Vtk::DataTypes::FLOAT32;
    };

  } // end namespace Vtk
} // end namespace Dune