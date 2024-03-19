#pragma once

#include <dune/functions/common/defaultderivativetraits.hh>

namespace Dune::Vtk
{
  /// Context indicating that a GridFunction generates a local-function from point data
  struct PointContext {};

  /// Context indicating that a GridFunction generates a local-function from cell data
  struct CellContext {};

  /// \brief Type-Traits to associate a GridFunction to a GridCreator.
  /**
    * Each GridCreator type should specialize this template and set `type` to the
    * corresponding GridFunction type, e.g. Vtk::ContinuousGridFunction or
    * Vtk::LagrangeGridFunction.
    *
    * \tparam GridCreator   A Type implementing the GridCreatorInterface
    * \tparam FieldType     Coefficient type of the data extracted from the file.
    * \tparam Context       A context-type for specialization of the local-function, e.g.,
    *                       Vtk::PointContext or Vtk::CellContext.
    **/
  template <class GridCreator, class FieldType, class Context>
  struct AssociatedGridFunction
  {
    using type = void;
  };


  template <class Element, class Range, class Domain>
  struct DummyLocalFunctionDerivative
  {
    using DerivativeRange = typename Functions::DefaultDerivativeTraits<Range(Domain)>::Range;
    void bind (Element const& element) { /* do nothing */ };
    void unbind () { /* do nothing */ }
    DerivativeRange operator() (Domain const& local) const
    {
      DUNE_THROW(Dune::NotImplemented,
        "The derivative is not implemented.");
    }
  };

} // end namespace Dune::Vtk
