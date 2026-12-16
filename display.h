#pragma once
#include <utility>
#include <optional>

void setWinCursor(short x,short y);

void toggleCursorVisibility(bool state);

std::pair<int,int> getScreenSize();