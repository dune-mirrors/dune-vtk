// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <dune/python/pybind11/pybind11.h>
#include <dune/python/pybind11/stl.h>
#include <dune/python/vtk/datacollector.hh>
#include <dune/vtk/vtkwriterbase.hh>

namespace Dune::Vtk {

// registerVtkWriter
// ---------------------

template< class GridWriter, class... options >
inline static void registerVtkWriter ( pybind11::handle scope,
                                       pybind11::class_< GridWriter, options... > cls )
{
  using GridView = typename GridWriter::GridView;
  using DataCollector = typename GridWriter::DataCollector;
  using GridFunction = Dune::Vtk::GridFunction<GridView>;

  cls.def( pybind11::init( [] ( const GridView& gv,
           Vtk::FormatTypes format,
           Vtk::DataTypes datatype,
           Vtk::DataTypes headertype,
           pybind11::args args) {
      return new GridWriter( Impl::pyMakeDataCollector(MetaType<DataCollector>{}, gv, args), format, datatype, headertype );
    }),
    pybind11::arg("grid"),
    pybind11::arg("format") = Vtk::FormatTypes::BINARY,
    pybind11::arg("datatype") = Vtk::DataTypes::FLOAT32,
    pybind11::arg("headertype") = Vtk::DataTypes::UINT32,
    pybind11::keep_alive< 1, 2 >());

  cls.def( "write",
      [] ( GridWriter &writer, const std::string &name ) {
        writer.write( name );
      },
      pybind11::arg("name") );
  cls.def( "write",
      [] ( GridWriter &writer, const std::string &name, int number ) {
        std::stringstream s; s << name << std::setw(5) << std::setfill('0') << number;
        writer.write( s.str());
      },
      pybind11::arg("name"),
      pybind11::arg("number") );

  cls.def( "addPointData",
      [] ( GridWriter &writer, GridFunction &f,
            RangeTypes range, DataTypes data
          ) {
        f.setRangeType(range);
        f.setDataType(data);
        writer.addPointData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"),
      pybind11::arg("range")=RangeTypes::AUTO,
      pybind11::arg("data")=DataTypes::FLOAT32
    );
  cls.def( "addPointData",
      [] ( GridWriter &writer, GridFunction &f,
            std::string &name,
            RangeTypes range, DataTypes data
          ) {
        f.setName(name);
        f.setRangeType(range);
        f.setDataType(data);
        writer.addPointData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("name"),
      pybind11::arg("range")=RangeTypes::AUTO,
      pybind11::arg("data")=DataTypes::FLOAT32
    );
  cls.def( "addPointData",
      [] ( GridWriter &writer, GridFunction &f,
            std::string &name,
            std::vector<int> &components,
            RangeTypes range, DataTypes data
          ) {
        f.setName(name);
        f.setRangeType(range);
        f.setDataType(data);
        f.setComponents(components);
        writer.addPointData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("name"),
      pybind11::arg("components"),
      pybind11::arg("range")=RangeTypes::AUTO,
      pybind11::arg("data")=DataTypes::FLOAT32
    );
  cls.def( "addPointData",
      [] ( GridWriter &writer, GridFunction &f,
            FieldInfo &info) {
        f.setFieldInfo(info);
        writer.addPointData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("info") );
  cls.def( "addPointData",
      [] ( GridWriter &writer, GridFunction &f,
            std::vector<int> &components, FieldInfo &info ) {
        f.setFieldInfo(info);
        f.setComponents(components);
        writer.addPointData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("components"), pybind11::arg("info") );

  cls.def( "addCellData",
      [] ( GridWriter &writer, GridFunction &f,
            RangeTypes range, DataTypes data
          ) {
        f.setRangeType(range);
        f.setDataType(data);
        writer.addCellData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"),
      pybind11::arg("range")=RangeTypes::AUTO,
      pybind11::arg("data")=DataTypes::FLOAT32
    );
  cls.def( "addCellData",
      [] ( GridWriter &writer, GridFunction &f,
            std::string &name,
            RangeTypes range, DataTypes data
          ) {
        f.setName(name);
        f.setRangeType(range);
        f.setDataType(data);
        writer.addCellData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("name"),
      pybind11::arg("range")=RangeTypes::AUTO,
      pybind11::arg("data")=DataTypes::FLOAT32
    );
  cls.def( "addCellData",
      [] ( GridWriter &writer, GridFunction &f,
            std::string &name,
            std::vector<int> &components,
            RangeTypes range, DataTypes data
          ) {
        f.setName(name);
        f.setRangeType(range);
        f.setDataType(data);
        f.setComponents(components);
        writer.addCellData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("name"),
      pybind11::arg("components"),
      pybind11::arg("range")=RangeTypes::AUTO,
      pybind11::arg("data")=DataTypes::FLOAT32
    );
  cls.def( "addCellData",
      [] ( GridWriter &writer, GridFunction &f,
            FieldInfo &info) {
        f.setFieldInfo(info);
        writer.addCellData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("info") );
  cls.def( "addCellData",
      [] ( GridWriter &writer, GridFunction &f,
            std::vector<int> &components, FieldInfo &info ) {
        f.setFieldInfo(info);
        f.setComponents(components);
        writer.addCellData(f);
      },
      pybind11::keep_alive< 1, 2 >(),
      pybind11::arg("f"), pybind11::arg("components"), pybind11::arg("info") );
}

} // end namespace Dune::Vtk
