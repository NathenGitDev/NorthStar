#include "drag_drop_target.h"

#include <algorithm>

namespace BrowserCtrl::Tabs::DragDrop {

int FindDropTargetIndex(const std::vector<int>& centers, int coordinate) noexcept {
  if (centers.empty()) return -1;
  const auto target = std::lower_bound(centers.begin(), centers.end(), coordinate);
  if (target == centers.end()) return static_cast<int>(centers.size()) - 1;
  return static_cast<int>(target - centers.begin());
}

}  // namespace BrowserCtrl::Tabs::DragDrop
