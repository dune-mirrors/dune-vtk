// SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
// SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later
#pragma once

#include <type_traits>

namespace Dune::Vtk
{
  template <class Factory, class... Args>
  using HasInsertVertex = decltype( std::declval<Factory>().insertVertex(std::declval<Args>()...) );

  namespace Impl
  {
    template <class GF, class = void>
    struct VertexIdType { using type = unsigned int; };

    template <class GF>
    struct VertexIdType<GF, typename GF::VertexId> { using type = typename GF::VertexId; };
  }

  template <class GF>
  using VertexId_t = typename Impl::VertexIdType<GF>::type;

} // end namespace Dune::Vtk
