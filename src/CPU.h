#pragma once

#include <array>
#include <cstdint>
#include "constants.h"

namespace ac8e {
    
class Memory;
class Display;
class Keyboard;

class CPU {
public:
    CPU(Memory& memory, Display& display, Keyboard& keyboard);

    void Reset();
    void EmulateCycle();

    [[nodiscard]] uint8_t GetDelayTimer() const;
    [[nodiscard]] uint8_t GetSoundTimer() const;

private:
    // Registers
    std::array<uint8_t, C8::NUM_REGISTERS>  m_v{};   // V0–VF
    uint16_t m_i;                                      // Index register
    uint16_t m_pc;                                     // Program counter
    std::array<uint16_t, C8::STACK_SIZE>    m_stack{};
    uint8_t  m_sp;                                     // Stack pointer
    uint8_t  m_delayTimer;
    uint8_t  m_soundTimer;
    uint16_t m_opcode;                   // Current opcode buffer

    // Non-owning references to subsystems
    Memory&   m_memory;
    Display&  m_display;
    Keyboard& m_keyboard;

    void Fetch();
    void Decode(uint16_t opcode);

    // Opcode handlers — named after the opcode mnemonic
    void op_00E0(); // CLS          — clear display
    void op_00EE(); // RET          — return from subroutine
    void op_1NNN(); // JP addr      — jump to NNN
    void op_2NNN(); // CALL addr    — call subroutine at NNN
    void op_3XNN(); // SE Vx, byte  — skip if Vx == NN
    void op_4XNN(); // SNE Vx, byte — skip if Vx != NN
    void op_5XY0(); // SE Vx, Vy   — skip if Vx == Vy
    void op_6XNN(); // LD Vx, byte  — Vx = NN
    void op_7XNN(); // ADD Vx, byte — Vx += NN (no carry flag)
    void op_8XY0(); // LD  Vx, Vy  — Vx = Vy
    void op_8XY1(); // OR  Vx, Vy  — Vx |= Vy
    void op_8XY2(); // AND Vx, Vy  — Vx &= Vy
    void op_8XY3(); // XOR Vx, Vy  — Vx ^= Vy
    void op_8XY4(); // ADD Vx, Vy  — Vx += Vy, VF = carry
    void op_8XY5(); // SUB Vx, Vy  — Vx -= Vy, VF = NOT borrow
    void op_8XY6(); // SHR Vx      — Vx >>= 1, VF = shifted-out bit
    void op_8XY7(); // SUBN Vx, Vy — Vx = Vy - Vx, VF = NOT borrow
    void op_8XYE(); // SHL Vx      — Vx <<= 1, VF = shifted-out bit
    void op_9XY0(); // SNE Vx, Vy  — skip if Vx != Vy
    void op_ANNN(); // LD I, addr  — I = NNN
    void op_BNNN(); // JP V0, addr — jump to NNN + V0
    void op_CXNN(); // RND Vx, byte — Vx = random() & NN
    void op_DXYN(); // DRW Vx, Vy, nibble — draw sprite
    void op_EX9E(); // SKP Vx      — skip if key Vx is pressed
    void op_EXA1(); // SKNP Vx     — skip if key Vx is not pressed
    void op_FX07(); // LD Vx, DT   — Vx = delayTimer
    void op_FX0A(); // LD Vx, K    — wait for key press, store in Vx
    void op_FX15(); // LD DT, Vx   — delayTimer = Vx
    void op_FX18(); // LD ST, Vx   — soundTimer = Vx
    void op_FX1E(); // ADD I, Vx   — I += Vx
    void op_FX29(); // LD F, Vx    — I = address of font sprite for digit Vx
    void op_FX33(); // LD B, Vx    — store BCD of Vx in memory[I..I+2]
    void op_FX55(); // LD [I], Vx  — store V0..Vx in memory starting at I
    void op_FX65(); // LD Vx, [I]  — read  V0..Vx from memory starting at I

    // Opcode field extractors — used in handlers instead of macros
    [[nodiscard]] constexpr uint8_t  vx()  const { return static_cast<uint8_t>((m_opcode & 0x0F00) >> 8); }
    [[nodiscard]] constexpr uint8_t  vy()  const { return static_cast<uint8_t>((m_opcode & 0x00F0) >> 4); }
    [[nodiscard]] constexpr uint8_t  nn()  const { return static_cast<uint8_t>(m_opcode & 0x00FF); }
    [[nodiscard]] constexpr uint16_t nnn() const { return static_cast<uint16_t>(m_opcode & 0x0FFF); }
    [[nodiscard]] constexpr uint8_t  n()   const { return static_cast<uint8_t>(m_opcode & 0x000F); }
};

}