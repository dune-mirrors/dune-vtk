#pragma once

#include <dune/geometry/referenceelements.hh>

namespace Dune::Vtk {

template <class GV, class D, class P>
  template <class T, class VtkFunction>
std::vector<T> DataCollectorInterface<GV,D,P>
  ::cellDataImpl (VtkFunction const& fct) const
{
  std::vector<T> data;
  data.reserve(this->numCells() * fct.numComponents());

  auto localFct = localFunction(fct);
  for (auto const& e : elements(gridView_, partition)) {
    localFct.bind(e);
    auto refElem = referenceElement<T,dim>(e.type());
    for (int comp = 0; comp < fct.numComponents(); ++comp) {
      auto value = localFct.evaluate(comp, refElem.position(0,0));
      if (e.type().isPyramid()) {
        data.emplace_back(value);
        data.emplace_back(value);
      } else {
        data.emplace_back(value);
      }
    }
    localFct.unbind();
  }
  return data;
}

} // end namespace Dune::Vtk
