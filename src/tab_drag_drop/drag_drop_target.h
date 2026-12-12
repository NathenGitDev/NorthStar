#pragma once

#include <vector>

namespace BrowserCtrl::Tabs::DragDrop {

// Returns the item whose center is nearest after the pointer crosses its
// midpoint. The returned index is always in [0, centers.size()), or -1.
int FindDropTargetIndex(const std::vector<int>& centers, int coordinate) noexcept;

}  // namespace BrowserCtrl::Tabs::DragDrop
