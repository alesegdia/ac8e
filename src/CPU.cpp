#include "CPU.h"
#include "Memory.h"
#include "Display.h"
#include "Keyboard.h"

#include <random>

namespace ac8e {
    

CPU::CPU(Memory& memory, Display& display, Keyboard& keyboard)
    : m_memory(memory)
    , m_display(display)
    , m_keyboard(keyboard)
    , m_i(0)
    , m_pc(C8::START_ADDRESS)
    , m_sp(0)
    , m_delayTimer(0)
    , m_soundTimer(0)
    , m_opcode(0)
{
    m_v.fill(0);
    m_stack.fill(0);
}

void CPU::Reset()
{
    m_v.fill(0);
    m_stack.fill(0);
    m_i          = 0;
    m_pc         = C8::START_ADDRESS;
    m_sp         = 0;
    m_delayTimer = 0;
    m_soundTimer = 0;
    m_opcode     = 0;
}

void CPU::EmulateCycle()
{
    Fetch();
    Decode(m_opcode);

    if (m_delayTimer > 0) --m_delayTimer;
    if (m_soundTimer > 0) --m_soundTimer;
}

uint8_t CPU::GetDelayTimer() const
{
    return m_delayTimer;
}

uint8_t CPU::GetSoundTimer() const
{
    return m_soundTimer;
}

// ---------------------------------------------------------------------------
// Internal helpers
// ---------------------------------------------------------------------------

void CPU::Fetch()
{
    m_opcode = static_cast<uint16_t>(
        (m_memory.read(m_pc) << 8) | m_memory.read(m_pc + 1));
    m_pc += 2;
}

void CPU::Decode(uint16_t opcode)
{
    const uint8_t nibble = (opcode & 0xF000) >> 12;

    switch (nibble) {
    case 0x0:
        if      (opcode == 0x00E0) op_00E0();
        else if (opcode == 0x00EE) op_00EE();
        break;
    case 0x1: op_1NNN(); break;
    case 0x2: op_2NNN(); break;
    case 0x3: op_3XNN(); break;
    case 0x4: op_4XNN(); break;
    case 0x5: op_5XY0(); break;
    case 0x6: op_6XNN(); break;
    case 0x7: op_7XNN(); break;
    case 0x8:
        switch (opcode & 0x000F) {
        case 0x0: op_8XY0(); break;
        case 0x1: op_8XY1(); break;
        case 0x2: op_8XY2(); break;
        case 0x3: op_8XY3(); break;
        case 0x4: op_8XY4(); break;
        case 0x5: op_8XY5(); break;
        case 0x6: op_8XY6(); break;
        case 0x7: op_8XY7(); break;
        case 0xE: op_8XYE(); break;
        }
        break;
    case 0x9: op_9XY0(); break;
    case 0xA: op_ANNN(); break;
    case 0xB: op_BNNN(); break;
    case 0xC: op_CXNN(); break;
    case 0xD: op_DXYN(); break;
    case 0xE:
        switch (opcode & 0x00FF) {
        case 0x9E: op_EX9E(); break;
        case 0xA1: op_EXA1(); break;
        }
        break;
    case 0xF:
        switch (opcode & 0x00FF) {
        case 0x07: op_FX07(); break;
        case 0x0A: op_FX0A(); break;
        case 0x15: op_FX15(); break;
        case 0x18: op_FX18(); break;
        case 0x1E: op_FX1E(); break;
        case 0x29: op_FX29(); break;
        case 0x33: op_FX33(); break;
        case 0x55: op_FX55(); break;
        case 0x65: op_FX65(); break;
        }
        break;
    }
}

// ---------------------------------------------------------------------------
// Opcode handlers
// ---------------------------------------------------------------------------

// 00E0 — CLS: clear the display
void CPU::op_00E0()
{
    m_display.clear();
}

// 00EE — RET: return from subroutine
void CPU::op_00EE()
{
    m_pc = m_stack[static_cast<size_t>(--m_sp)];
}

// 1NNN — JP addr: jump to address NNN
void CPU::op_1NNN()
{
    m_pc = nnn();
}

// 2NNN — CALL addr: call subroutine at NNN
void CPU::op_2NNN()
{
    m_stack[static_cast<size_t>(m_sp++)] = m_pc;
    m_pc = nnn();
}

// 3XNN — SE Vx, byte: skip next instruction if Vx == NN
void CPU::op_3XNN()
{
    if (m_v[vx()] == nn()) m_pc += 2;
}

// 4XNN — SNE Vx, byte: skip next instruction if Vx != NN
void CPU::op_4XNN()
{
    if (m_v[vx()] != nn()) m_pc += 2;
}

// 5XY0 — SE Vx, Vy: skip next instruction if Vx == Vy
void CPU::op_5XY0()
{
    if (m_v[vx()] == m_v[vy()]) m_pc += 2;
}

// 6XNN — LD Vx, byte: set Vx = NN
void CPU::op_6XNN()
{
    m_v[vx()] = nn();
}

// 7XNN — ADD Vx, byte: set Vx = Vx + NN (no carry flag change)
void CPU::op_7XNN()
{
    m_v[vx()] += nn();
}

// 8XY0 — LD Vx, Vy: set Vx = Vy
void CPU::op_8XY0()
{
    m_v[vx()] = m_v[vy()];
}

// 8XY1 — OR Vx, Vy: set Vx = Vx | Vy
void CPU::op_8XY1()
{
    m_v[vx()] |= m_v[vy()];
}

// 8XY2 — AND Vx, Vy: set Vx = Vx & Vy
void CPU::op_8XY2()
{
    m_v[vx()] &= m_v[vy()];
}

// 8XY3 — XOR Vx, Vy: set Vx = Vx ^ Vy
void CPU::op_8XY3()
{
    m_v[vx()] ^= m_v[vy()];
}

// 8XY4 — ADD Vx, Vy: set Vx = Vx + Vy, VF = carry
void CPU::op_8XY4()
{
    const uint16_t result = static_cast<uint16_t>(m_v[vx()]) + static_cast<uint16_t>(m_v[vy()]);
    const uint8_t  carry  = (result > 0xFF) ? 1 : 0;
    m_v[vx()] = static_cast<uint8_t>(result & 0xFF);
    m_v[0xF] = carry;
}

// 8XY5 — SUB Vx, Vy: set Vx = Vx - Vy, VF = NOT borrow (1 if Vx >= Vy)
void CPU::op_8XY5()
{
    const uint8_t x = vx();
    const uint8_t notBorrow = (m_v[x] >= m_v[vy()]) ? 1 : 0;
    m_v[x] -= m_v[vy()];
    m_v[0xF] = notBorrow;
}

// 8XY6 — SHR Vx: shift Vx right by 1, VF = shifted-out LSB
void CPU::op_8XY6()
{
    const uint8_t x = vx();
    const uint8_t lsb = m_v[x] & 0x1;
    m_v[x] >>= 1;
    m_v[0xF] = lsb;
}

// 8XY7 — SUBN Vx, Vy: set Vx = Vy - Vx, VF = NOT borrow (1 if Vy >= Vx)
void CPU::op_8XY7()
{
    const uint8_t x = vx();
    const uint8_t notBorrow = (m_v[vy()] >= m_v[x]) ? 1 : 0;
    m_v[x] = m_v[vy()] - m_v[x];
    m_v[0xF] = notBorrow;
}

// 8XYE — SHL Vx: shift Vx left by 1, VF = shifted-out MSB
void CPU::op_8XYE()
{
    const uint8_t x = vx();
    const uint8_t msb = (m_v[x] >> 7) & 0x1;
    m_v[x] <<= 1;
    m_v[0xF] = msb;
}

// 9XY0 — SNE Vx, Vy: skip next instruction if Vx != Vy
void CPU::op_9XY0()
{
    if (m_v[vx()] != m_v[vy()]) m_pc += 2;
}

// ANNN — LD I, addr: set I = NNN
void CPU::op_ANNN()
{
    m_i = nnn();
}

// BNNN — JP V0, addr: jump to address NNN + V0
void CPU::op_BNNN()
{
    m_pc = static_cast<uint16_t>(nnn() + m_v[0x0]);
}

// CXNN — RND Vx, byte: set Vx = random byte & NN
void CPU::op_CXNN()
{
    static std::mt19937 s_rng{std::random_device{}()};
    static std::uniform_int_distribution<uint16_t> s_dist{0, 255};
    m_v[vx()] = static_cast<uint8_t>(s_dist(s_rng)) & nn();
}

// DXYN — DRW Vx, Vy, nibble: draw N-byte sprite at (Vx, Vy); VF = collision
void CPU::op_DXYN()
{
    m_v[0xF] = m_display.draw(m_v[vx()], m_v[vy()], m_memory.data().subspan(m_i, n())) ? 1 : 0;
}

// EX9E — SKP Vx: skip next instruction if key Vx is pressed
void CPU::op_EX9E()
{
    if (m_keyboard.IsPressed(m_v[vx()])) m_pc += 2;
}

// EXA1 — SKNP Vx: skip next instruction if key Vx is not pressed
void CPU::op_EXA1()
{
    if (!m_keyboard.IsPressed(m_v[vx()])) m_pc += 2;
}

// FX07 — LD Vx, DT: set Vx = delay timer
void CPU::op_FX07()
{
    m_v[vx()] = m_delayTimer;
}

// FX0A — LD Vx, K: wait for a key to be pressed then released, store in Vx.
//        Implemented by re-executing this opcode until a key is available.
void CPU::op_FX0A()
{
    const uint8_t key = m_keyboard.GetLastPressed();
    if (key == Keyboard::kNoKey) {
        m_pc -= 2; // re-execute next cycle, rewind 1pc (2 bytes)
    } else {
        m_v[vx()] = key;
        m_keyboard.ClearLastPressed();
    }
}

// FX15 — LD DT, Vx: set delay timer = Vx
void CPU::op_FX15()
{
    m_delayTimer = m_v[vx()];
}

// FX18 — LD ST, Vx: set sound timer = Vx
void CPU::op_FX18()
{
    m_soundTimer = m_v[vx()];
}

// FX1E — ADD I, Vx: set I = I + Vx
void CPU::op_FX1E()
{
    m_i += m_v[vx()];
}

// FX29 — LD F, Vx: set I to the address of the font sprite for digit Vx
void CPU::op_FX29()
{
    m_i = static_cast<uint16_t>(C8::FONT_START + (m_v[vx()] & 0xF) * 5);
}

// FX33 — LD B, Vx: store BCD representation of Vx in memory[I], [I+1], [I+2]
void CPU::op_FX33()
{
    const uint8_t value = m_v[vx()];
    m_memory.write(m_i,     value / 100);
    m_memory.write(m_i + 1, (value / 10) % 10);
    m_memory.write(m_i + 2, value % 10);
}

// FX55 — LD [I], Vx: store registers V0..Vx in memory starting at I
void CPU::op_FX55()
{
    const uint8_t x = vx();
    for (uint8_t i = 0; i <= x; ++i)
        m_memory.write(m_i + i, m_v[i]);
}

// FX65 — LD Vx, [I]: read registers V0..Vx from memory starting at I
void CPU::op_FX65()
{
    const uint8_t x = vx();
    for (uint8_t i = 0; i <= x; ++i)
        m_v[i] = m_memory.read(m_i + i);
}


}