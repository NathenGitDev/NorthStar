#include "drag_drop_session.h"

#include <cstdlib>

namespace BrowserCtrl::Tabs::DragDrop {

bool DragDropSession::Begin(int source_index, int item_count, int x, int y) {
  Cancel();
  if (source_index < 0 || source_index >= item_count) return false;
  source_index_ = source_index;
  target_index_ = source_index;
  origin_x_ = x;
  origin_y_ = y;
  active_ = true;
  return true;
}

bool DragDropSession::Update(int x, int y, int target_index, int item_count,
                             int horizontal_threshold, int vertical_threshold) {
  if (!active_ || item_count <= 0) return false;
  if (!dragging_ &&
      std::abs(x - origin_x_) < horizontal_threshold &&
      std::abs(y - origin_y_) < vertical_threshold) {
    return false;
  }
  dragging_ = true;
  if (target_index >= 0 && target_index < item_count)
    target_index_ = target_index;
  return true;
}

bool DragDropSession::IsDragging() const noexcept {
  return active_ && dragging_;
}

std::optional<TabMove> DragDropSession::Finish(int item_count) {
  if (!active_) return std::nullopt;
  std::optional<TabMove> result;
  if (dragging_ && source_index_ >= 0 && source_index_ < item_count &&
      target_index_ >= 0 && target_index_ < item_count &&
      source_index_ != target_index_) {
    result = TabMove{source_index_, target_index_};
  }
  Cancel();
  return result;
}

void DragDropSession::Cancel() noexcept {
  source_index_ = -1;
  target_index_ = -1;
  origin_x_ = 0;
  origin_y_ = 0;
  active_ = false;
  dragging_ = false;
}

}  // namespace BrowserCtrl::Tabs::DragDrop
