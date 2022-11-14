#pragma once

#include <numeric>
#include <vector>

#include <dune/geometry/referenceelements.hh>
#include <dune/grid/common/partitionset.hh>
#include <dune/grid/utility/globalindexset.hh>
#include <dune/vtk/types.hh>

#include "unstructureddatacollector.hh"

namespace Dune
{
  namespace Vtk
  {
    /// Implementation of \ref DataCollector for linear cells, with continuous data.
    template <class GridView, class Partition = Partitions::InteriorBorder>
    class ContinuousDataCollector
        : public UnstructuredDataCollectorInterface<GridView, ContinuousDataCollector<GridView,Partition>, Partition>
    {
      using Self = ContinuousDataCollector;
      using Super = UnstructuredDataCollectorInterface<GridView, Self, Partition>;

      static constexpr bool allPartition = std::is_same_v<Partition,Partitions::All> || std::is_same_v<typename GridView::Communication, Dune::Communication<No_Comm>>;

    public:
      using Super::dim;
      using Super::partition;

    public:
      ContinuousDataCollector (GridView const& gridView)
        : Super(gridView)
      {}

      /// Collect the vertex indices
      void updateImpl ()
      {
        if (allPartition || gridView_.comm().size() == 1) {
          numPoints_ = gridView_.size(dim);
          numCells_ = gridView_.size(0);
        } else {
          numPoints_ = 0;
          numCells_ = 0;

          indexMap_.resize(gridView_.size(dim));
          auto const& indexSet = gridView_.indexSet();

          // traverse the elements and count vertices and cells
          std::vector<bool> assigned(gridView_.size(dim), false);
          for (auto const& element : elements(gridView_, partition)) {
            numCells_++;
            unsigned int vertices = element.subEntities(dim);
            for (unsigned int i = 0; i < vertices; ++i) {
              std::size_t idx = indexSet.subIndex(element, i, dim);
              if (!assigned[idx]) {
                assigned[idx] = true;
                indexMap_[idx] = std::int64_t(numPoints_++);
              }
            }
          }
        }
      }

      /// Return number of grid vertices
      std::uint64_t numPointsImpl () const
      {
        return numPoints_;
      }

      /// Return the coordinates of all grid vertices in the order given by the indexSet
      template <class T>
      std::vector<T> pointsImpl () const
      {
        std::vector<T> data(numPoints_ * 3);
        auto const& indexSet = gridView_.indexSet();
        for (auto const& element : elements(gridView_, partition)) {
          auto geometry = element.geometry();
          unsigned int vertices = geometry.corners();
          for (unsigned int i = 0; i < vertices; ++i) {
            std::size_t idx = 3 * pointIndex(indexSet.subIndex(element, i, dim));

            auto v = geometry.corner(i);
            for (std::size_t j = 0; j < v.size(); ++j)
              data[idx + j] = T(v[j]);
            for (std::size_t j = v.size(); j < 3u; ++j)
              data[idx + j] = T(0);
          }
        }
        return data;
      }

      /// Return a vector of global unique ids of the points
      std::vector<std::uint64_t> pointIdsImpl () const
      {
        std::vector<std::uint64_t> data(numPoints_);
        auto const& indexSet = gridView_.indexSet();
        GlobalIndexSet<GridView> globalIndexSet(gridView_, dim);
        std::vector<bool> assigned(numPoints_, false);
        for (auto const& element : elements(gridView_, partition)) {
          unsigned int vertices = element.subEntities(dim);
          for (unsigned int i = 0; i < vertices; ++i) {
            std::size_t idx = pointIndex(indexSet.subIndex(element, i, dim));
            if (!assigned[idx]) {
              assigned[idx] = true;
              data[idx] = globalIndexSet.subIndex(element, i, dim);
            }
          }
        }
        return data;
      }

      /// Return number of grid cells
      std::uint64_t numCellsImpl () const
      {
        return numCells_;
      }

      /// Return the types, offsets and connectivity of the cells, using the same connectivity as
      /// given by the grid.
      Cells cellsImpl () const
      {
        auto const& indexSet = gridView_.indexSet();
        auto types = indexSet.types(0);
        int maxVertices = std::accumulate(types.begin(), types.end(), 1,
        [](int m, GeometryType t) {
          auto refElem = referenceElement<double,dim>(t);
          return std::max(m, refElem.size(dim));
        });

        Cells cells;
        cells.connectivity.reserve(numCells_ * maxVertices);
        cells.offsets.reserve(numCells_);
        cells.types.reserve(numCells_);

        std::int64_t old_o = 0;
        for (auto const& c : elements(gridView_, partition)) {
          Vtk::CellType cellType(c.type());
          for (unsigned int j = 0; j < c.subEntities(dim); ++j)
            cells.connectivity.emplace_back(
              pointIndex(indexSet.subIndex(c,cellType.permutation(j),dim)));
          cells.offsets.push_back(old_o += c.subEntities(dim));
          cells.types.push_back(cellType.type());
        }
        return cells;
      }

      /// Evaluate the `fct` at the corners of the elements
      template <class T, class GlobalFunction>
      std::vector<T> pointDataImpl (GlobalFunction const& fct) const
      {
        std::vector<T> data(numPoints_ * fct.numComponents());
        auto const& indexSet = gridView_.indexSet();
        auto localFct = localFunction(fct);
        for (auto const& e : elements(gridView_, partition)) {
          localFct.bind(e);
          Vtk::CellType cellType{e.type()};
          auto refElem = referenceElement(e.geometry());
          for (unsigned int j = 0; j < e.subEntities(dim); ++j) {
            std::size_t idx = fct.numComponents() * pointIndex(indexSet.subIndex(e,cellType.permutation(j),dim));
            for (int comp = 0; comp < fct.numComponents(); ++comp)
              data[idx + comp] = T(localFct.evaluate(comp, refElem.position(cellType.permutation(j),dim)));
          }
          localFct.unbind();
        }
        return data;
      }

    private:
      // map the index from indexSet to a unique index in range [0,numPoints_)
      std::size_t pointIndex (std::size_t idx) const
      {
        if constexpr(allPartition)
          return idx;
        else if (gridView_.comm().size() == 1)
          return idx;
        else
          return indexMap_[idx];
      }

    protected:
      using Super::gridView_;
      std::uint64_t numPoints_ = 0;
      std::uint64_t numCells_ = 0;
      std::vector<std::int64_t> indexMap_;
    };

  } // end namespace Vtk
} // end namespace Dune
