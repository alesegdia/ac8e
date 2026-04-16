#pragma once

#include <cstdint>

namespace ac8e {
    
namespace C8 {

constexpr uint16_t RAM_SIZE       = 4096;
constexpr uint8_t  SCREEN_WIDTH   = 64;
constexpr uint8_t  SCREEN_HEIGHT  = 32;
constexpr uint8_t  STACK_SIZE     = 16;
constexpr uint8_t  NUM_REGISTERS  = 16;
constexpr uint16_t START_ADDRESS  = 0x200;
constexpr uint16_t FONT_START     = 0x050;
constexpr uint8_t  FONT_SIZE      = 80;   // 16 chars × 5 bytes
constexpr uint16_t CPU_SPEED      = 700;  // cycles/sec
constexpr uint8_t  TIMER_FREQ     = 60;   // Hz

} // namespace C8

}
