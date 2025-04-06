// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
// -*- tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 2 -*-
// vi: set et ts=4 sw=2 sts=2:

#include <dune/vtk/types.hh>
#include <dune/vtk/datacollectors/subdivisiondatacollector.hh>

#include <dune/python/pybind11/pybind11.h>

PYBIND11_MODULE( _vtk, module )
{
  {
    using namespace Dune::Vtk;
    pybind11::enum_< FormatTypes > formatTypes( module, "FormatTypes" );
    for (const auto e : formatTypesList)
      formatTypes.value( to_string(e).c_str(), e );
    pybind11::enum_< RangeTypes > rangeTypes( module, "RangeTypes" );
    for (const auto e : rangeTypesList)
      rangeTypes.value( to_string(e).c_str(), e );
    pybind11::enum_< DataTypes > dataTypes( module, "DataTypes" );
    for (const auto e : dataTypesLists)
      dataTypes.value( to_string(e).c_str(), e );

    pybind11::enum_< Subdivision > subdivision( module, "Subdivision" );
    subdivision.value("refinement", Subdivision::REFINEMENT);
    subdivision.value("triangulation", Subdivision::TRIANGULATION);

    pybind11::enum_< CellType::Parametrization > param( module, "CellType" );
    param.value("linear", CellType::Parametrization::LINEAR);
    param.value("quadratic", CellType::Parametrization::QUADRATIC);
    param.value("multiquadratic", CellType::Parametrization::MULTI_QUADRATIC);
    param.value("lagrange", CellType::Parametrization::LAGRANGE);

    pybind11::class_<FieldInfo> fieldInfo(module, "FieldInfo" );
    fieldInfo.def( pybind11::init(
      [](std::string name, RangeTypes range, DataTypes data)
      { return new FieldInfo(name, range, data); }
      ), pybind11::arg("name"),
         pybind11::arg("range")=RangeTypes::AUTO,
         pybind11::arg("data")=DataTypes::FLOAT32 );
  }
}
