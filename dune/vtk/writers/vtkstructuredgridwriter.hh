#pragma once

#include <array>
#include <iosfwd>
#include <map>

#include <dune/vtk/filewriter.hh>
#include <dune/vtk/function.hh>
#include <dune/vtk/types.hh>
#include <dune/vtk/datacollectors/structureddatacollector.hh>

#include <dune/vtk/vtkwriterinterface.hh>

namespace Dune
{
  namespace Vtk
  {
    /// File-Writer for StructuredGrid VTK .vts files
    /**
    * Requirement:
    * - DataCollector must be a model of \ref StructuredDataCollector
    **/
    template <class GridView, class DataCollector = Vtk::StructuredDataCollector<GridView>>
    class VtkStructuredGridWriter
        : public VtkWriterInterface<GridView, DataCollector>
    {
      static constexpr int dimension = GridView::dimension;

      using Super = VtkWriterInterface<GridView, DataCollector>;
      using pos_type = typename Super::pos_type;

    public:
      /// forwarding constructor to \ref VtkWriterInterface
      using Super::Super;

    private:
      /// Write a serial VTK file in Unstructured format
      virtual void writeSerialFile (std::ofstream& out) const override;

      /// Write a parallel VTK file `pfilename.pvtu` in Unstructured format,
      /// with `size` the number of pieces and serial files given by `pfilename_p[i].vtu`
      /// for [i] in [0,...,size).
      virtual void writeParallelFile (std::ofstream& out, std::string const& pfilename, int size) const override;

      virtual std::string fileExtension () const override
      {
        return "vts";
      }

      virtual void writeGridAppended (std::ofstream& out, std::vector<std::uint64_t>& blocks) const override;

    private:
      using Super::dataCollector_;
      using Super::format_;
      using Super::datatype_;

      // attached data
      using Super::pointData_;
      using Super::cellData_;
    };

    // deduction guides
    template <class GridView,
      class = std::void_t<typename GridView::IndexSet>>
    VtkStructuredGridWriter(GridView const&, Vtk::FormatTypes = Vtk::BINARY, Vtk::DataTypes = Vtk::FLOAT32)
      -> VtkStructuredGridWriter<GridView, Vtk::StructuredDataCollector<GridView>>;

    template <class DataCollector,
      class = std::void_t<typename DataCollector::GridView>>
    VtkStructuredGridWriter(DataCollector&, Vtk::FormatTypes = Vtk::BINARY, Vtk::DataTypes = Vtk::FLOAT32)
      -> VtkStructuredGridWriter<typename DataCollector::GridView, DataCollector>;

    template <class DataCollector,
      class = std::void_t<typename DataCollector::GridView>>
    VtkStructuredGridWriter(std::shared_ptr<DataCollector>, Vtk::FormatTypes = Vtk::BINARY, Vtk::DataTypes = Vtk::FLOAT32)
      -> VtkStructuredGridWriter<typename DataCollector::GridView, DataCollector>;

  } // end namespace Vtk
} // end namespace Dune

#include "vtkstructuredgridwriter.impl.hh"
