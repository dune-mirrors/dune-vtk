#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <dune/common/ftraits.hh>
#include <dune/common/typelist.hh>
#include <dune/geometry/type.hh>
#include <dune/vtk/utility/errors.hh>

namespace Dune
{
  namespace Vtk
  {
    enum FormatTypes {
      ASCII      = 1<<0,
      BINARY     = 1<<1,
      COMPRESSED = 1<<2,
      APPENDED = BINARY | COMPRESSED
    };
    std::string to_string (FormatTypes);

    enum DataTypes {
      UNKNOWN = 0,
      INT8, UINT8,
      INT16, UINT16,
      INT32, UINT32,
      INT64, UINT64,
      FLOAT32 = 32,
      FLOAT64 = 64
    };
    std::string to_string (DataTypes);

    enum CellParametrization {
      LINEAR,
      QUADRATIC,
      LAGRANGE
    };

    enum CellTypes : std::uint8_t {
      // Linear VTK cell types
      VERTEX         = 1,
      /* POLY_VERTEX    = 2, // not supported */
      LINE           = 3,
      /* POLY_LINE      = 4, // not supported */
      TRIANGLE       = 5,
      /* TRIANGLE_STRIP = 6, // not supported */
      POLYGON        = 7,
      /* PIXEL          = 8, // not supported */
      QUAD           = 9,
      TETRA          = 10,
      /* VOXEL          = 11, // not supported */
      HEXAHEDRON     = 12,
      WEDGE          = 13,
      PYRAMID        = 14,
      // Quadratic VTK cell types
      QUADRATIC_EDGE       = 21,
      QUADRATIC_TRIANGLE   = 22,
      QUADRATIC_QUAD       = 23,
      QUADRATIC_TETRA      = 24,
      QUADRATIC_HEXAHEDRON = 25,
      // Arbitrary order Lagrange elements
      LAGRANGE_CURVE = 68,
      LAGRANGE_TRIANGLE = 69,
      LAGRANGE_QUADRILATERAL = 70,
      LAGRANGE_TETRAHEDRON = 71,
      LAGRANGE_HEXAHEDRON = 72,
      LAGRANGE_WEDGE = 73,
      LAGRANGE_PYRAMID = 74,
    };
    GeometryType to_geometry (std::uint8_t);

    struct Map
    {
      static std::map<std::string, DataTypes> to_datatype; // String -> DataTypes

      static constexpr DataTypes typeImpl (MetaType<std::int8_t>)   { return INT8; }
      static constexpr DataTypes typeImpl (MetaType<std::uint8_t>)  { return UINT8; }
      static constexpr DataTypes typeImpl (MetaType<std::int16_t>)  { return INT16; }
      static constexpr DataTypes typeImpl (MetaType<std::uint16_t>) { return UINT16; }
      static constexpr DataTypes typeImpl (MetaType<std::int32_t>)  { return INT32; }
      static constexpr DataTypes typeImpl (MetaType<std::uint32_t>) { return UINT32; }
      static constexpr DataTypes typeImpl (MetaType<std::int64_t>)  { return INT64; }
      static constexpr DataTypes typeImpl (MetaType<std::uint64_t>) { return UINT64; }
      static constexpr DataTypes typeImpl (MetaType<float>)       { return FLOAT32; }
      static constexpr DataTypes typeImpl (MetaType<double>)      { return FLOAT64; }
      static constexpr DataTypes typeImpl (MetaType<long double>) { return FLOAT64; }

      template <class T>
      static constexpr DataTypes type () { return typeImpl(MetaType<typename FieldTraits<T>::field_type>{}); }
    };


    /// Map a given enum DataType to a type passed to Caller as \ref MetaType
    template <class Caller>
    void mapDataTypes (Vtk::DataTypes t, Caller caller)
    {
      switch (t) {
        case INT8:    caller(MetaType<std::int8_t>{});   break;
        case UINT8:   caller(MetaType<std::uint8_t>{});  break;
        case INT16:   caller(MetaType<std::int16_t>{});  break;
        case UINT16:  caller(MetaType<std::uint16_t>{}); break;
        case INT32:   caller(MetaType<std::int32_t>{});  break;
        case UINT32:  caller(MetaType<std::uint32_t>{}); break;
        case INT64:   caller(MetaType<std::int64_t>{});  break;
        case UINT64:  caller(MetaType<std::uint64_t>{}); break;
        case FLOAT32: caller(MetaType<float>{});         break;
        case FLOAT64: caller(MetaType<double>{});        break;
        default:
          VTK_ASSERT_MSG(false, "Unsupported type " + to_string(t));
          break;
      }
    }

    /// Map two DataTypes as type parameters to the Caller
    template <class Caller>
    void mapDataTypes (Vtk::DataTypes t1, Vtk::DataTypes t2, Caller caller)
    {
      mapDataTypes(t1, [&](auto type1) {
        mapDataTypes(t2, [&](auto type2) {
          caller(type1, type2);
        });
      });
    }

    /// Map three DataTypes as type parameters to the Caller
    template <class Caller>
    void mapDataTypes (Vtk::DataTypes t1, Vtk::DataTypes t2, Vtk::DataTypes t3, Caller caller)
    {
      mapDataTypes(t1, [&](auto type1) {
        mapDataTypes(t2, [&](auto type2) {
          mapDataTypes(t3, [&](auto type3) {
            caller(type1, type2, type3);
          });
        });
      });
    }


    /// Mapping of Dune geometry types to VTK cell types
    class CellType
    {
    public:
      CellType (GeometryType const& t, CellParametrization = LINEAR);

      /// Return VTK Cell type
      std::uint8_t type () const
      {
        return type_;
      }

      /// Return a permutation of Dune elemenr vertices to conform to VTK element numbering
      int permutation (int idx) const
      {
        return permutation_[idx];
      }

      bool noPermutation () const
      {
        return noPermutation_;
      }

    private:
      std::uint8_t type_;
      std::vector<int> permutation_;
      bool noPermutation_ = true;
    };


    class FieldInfo
    {
    public:
      FieldInfo (std::string name, int ncomps)
        : name_(std::move(name))
        , ncomps_(ncomps)
      {}

      /// The name of the data field
      std::string const& name () const
      {
        return name_;
      }

      /// The number of components in the data field.
      int ncomps () const
      {
        return ncomps_;
      }

    private:
      std::string name_;
      int ncomps_;
    };

  } // end namespace Vtk
} // end namespace Dune
