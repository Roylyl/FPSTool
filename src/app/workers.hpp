#pragma once

#include <platform/windows/worker_control.hpp>

namespace app::workers
{

using control = platform::windows::worker_control;
void game(control);
void combat(control);
void watchdog(control);

}
