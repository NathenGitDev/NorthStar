#pragma once

#include <optional>

namespace BrowserCtrl::Tabs::DragDrop {

struct TabMove {
  int from_index = -1;
  int to_index = -1;
};

class DragDropSession {
 public:
  bool Begin(int source_index, int item_count, int x, int y);
  bool Update(int x, int y, int target_index, int item_count,
              int horizontal_threshold, int vertical_threshold);
  bool IsDragging() const noexcept;
  std::optional<TabMove> Finish(int item_count);
  void Cancel() noexcept;

 private:
  int source_index_ = -1;
  int target_index_ = -1;
  int origin_x_ = 0;
  int origin_y_ = 0;
  bool active_ = false;
  bool dragging_ = false;
};

}  // namespace BrowserCtrl::Tabs::DragDrop
