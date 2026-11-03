#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

#include "Chip8.hpp"

class Chip8Test : public ::testing::Test {
protected:
    Chip8 chip8;
};

//
// Initialization
//

TEST_F(Chip8Test, RegistersStartAtZero) {
    for (std::size_t i = 0; i < Chip8::RegisterCount; ++i) {
        EXPECT_EQ(chip8.registers()[i], 0) << "Register V" << i << " was not initialized to zero";
    }
}

TEST_F(Chip8Test, ProgramMemoryStartsAtZero) {
    for (std::size_t i = Chip8::StartAddress; i < Chip8::MemorySize; ++i) {
        EXPECT_EQ(chip8.memory()[i], 0);
    }
}

TEST_F(Chip8Test, FontSetLoadedCorrectly) {
    for (std::size_t i = 0; i < Chip8::FontTableSize; ++i) {
        EXPECT_EQ(chip8.memory()[Chip8::FontStartAddress + i], Chip8::fontTable[i]);
    }
}

TEST_F(Chip8Test, StackStartsAtZero) {
    for (std::size_t i = 0; i < Chip8::StackSize; ++i) {
        EXPECT_EQ(chip8.stack()[i], 0) << "Stack entry " << i << " was not initialized to zero";
    }
}

TEST_F(Chip8Test, KeypadStartsAtZero) {
    for (std::size_t i = 0; i < Chip8::KeyCount; ++i) {
        EXPECT_EQ(chip8.keypad()[i], 0);
    }
}

TEST_F(Chip8Test, DisplayStartsAtZero) {
    for (std::size_t i = 0; i < Chip8::DisplayWidth * Chip8::DisplayHeight; ++i) {
        EXPECT_EQ(chip8.display()[i], 0);
    }
}

TEST_F(Chip8Test, ProgramCounterStartsAtStartAddress) {
    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress);
}

TEST_F(Chip8Test, OpcodeStartsAtStartAddress) {
    EXPECT_EQ(chip8.opcode(), 0);
}

TEST_F(Chip8Test, IndexRegisterStartsAtZero) {
    EXPECT_EQ(chip8.indexRegister(), 0);
}

TEST_F(Chip8Test, StackPointerStartsAtZero) {
    EXPECT_EQ(chip8.stackPointer(), 0);
}

TEST_F(Chip8Test, DelayTimerStartsAtZero) {
    EXPECT_EQ(chip8.delayTimer(), 0);
}

TEST_F(Chip8Test, SoundTimerStartsAtZero) {
    EXPECT_EQ(chip8.soundTimer(), 0);
}

TEST_F(Chip8Test, DrawFlagStartsAtZero) {
    EXPECT_EQ(chip8.drawFlag(), 0);
}

//
// Behavior
//

TEST_F(Chip8Test, ReadRomLoadsBytesIntoMemory) {
    const std::string romName = "test.rom";

    {
        std::ofstream file(romName, std::ios::binary);
        file.put(static_cast<char>(0x12));
        file.put(static_cast<char>(0x34));
    }

    ASSERT_TRUE(chip8.readRom(romName));

    EXPECT_EQ(chip8.memory()[Chip8::StartAddress], 0x12);
    EXPECT_EQ(chip8.memory()[Chip8::StartAddress + 1], 0x34);

    std::filesystem::remove(romName);
}

TEST_F(Chip8Test, CpuFetchReadsOpcodeAndAdvancesProgramCounter) {
    constexpr uint8_t highByte = 0x12;
    constexpr uint8_t lowByte = 0x34;

    chip8.writeMemory(Chip8::StartAddress, highByte);
    chip8.writeMemory(Chip8::StartAddress + 1, lowByte);

    chip8.cpuFetch();

    EXPECT_EQ(chip8.opcode(), 0x1234);
    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, UpdateTimersDoesNotUnderflowTimers) {
    chip8.setDelayTimer(0);
    chip8.setSoundTimer(0);

    chip8.updateTimers();

    EXPECT_EQ(chip8.delayTimer(), 0);
    EXPECT_EQ(chip8.soundTimer(), 0);
}

TEST_F(Chip8Test, UpdateTimersDecrementsTimer) {
    chip8.setDelayTimer(5);
    chip8.setSoundTimer(5);

    chip8.updateTimers();

    EXPECT_EQ(chip8.delayTimer(), 4);
    EXPECT_EQ(chip8.soundTimer(), 4);
}

TEST_F(Chip8Test, ResetDrawFlagClearsDrawFlag) {
    chip8.writeDrawFlag(true);

    chip8.resetDrawFlag();

    EXPECT_FALSE(chip8.drawFlag());
}

//
// Instructions
//

TEST_F(Chip8Test, Opcode00E0ClearsDisplay) {
    chip8.writeDisplay(0, 1);
    chip8.writeDisplay(100, 1);
    chip8.writeDisplay(500, 1);

    chip8.writeMemory(Chip8::StartAddress, 0x00);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xE0);

    chip8.cpuCycle();

    for (std::size_t i = 0; i < Chip8::DisplayWidth * Chip8::DisplayHeight; ++i) {
        EXPECT_EQ(chip8.display()[i], 0);
    }
}

TEST_F(Chip8Test, Opcode00EEReturnsFromSubroutine) {
    chip8.pushStack(0x234);

    chip8.writeMemory(Chip8::StartAddress, 0x00);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xEE);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), 0x234);
    EXPECT_EQ(chip8.stackPointer(), 0);
}

TEST_F(Chip8Test, Opcode1nnnJumpsToAddress) {
    chip8.writeMemory(Chip8::StartAddress, 0x14);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x56);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), 0x456);
}

TEST_F(Chip8Test, Opcode2nnnCallsSubroutine) {
    chip8.writeMemory(Chip8::StartAddress, 0x24);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x56);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), 0x456);
    EXPECT_EQ(chip8.stackPointer(), 1);
    EXPECT_EQ(chip8.stack()[0], Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, Opcode3xkkSkipsWhenEqual) {
    chip8.writeRegister(1, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x31);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xAB);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 4);
}

TEST_F(Chip8Test, Opcode3xkkDoesNotSkipWhenNotEqual) {
    chip8.writeRegister(1, 0xAA);

    chip8.writeMemory(Chip8::StartAddress, 0x31);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xAB);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, Opcode4xkkSkipsWhenNotEqual) {
    chip8.writeRegister(1, 0xAA);

    chip8.writeMemory(Chip8::StartAddress, 0x41);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xAB);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 4);
}

TEST_F(Chip8Test, Opcode4xkkDoesNotSkipWhenEqual) {
    chip8.writeRegister(1, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x41);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xAB);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, Opcode5xy0SkipsWhenRegistersEqual) {
    chip8.writeRegister(1, 0xAB);
    chip8.writeRegister(2, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x51);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x20);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 4);
}

TEST_F(Chip8Test, Opcode5xy0DoesNotSkipWhenRegistersDiffer) {
    chip8.writeRegister(1, 0xAA);
    chip8.writeRegister(2, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x51);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x20);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, Opcode6xkkLoadsValueIntoRegister) {
    chip8.writeMemory(Chip8::StartAddress, 0x61);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xAB);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0xAB);
}

TEST_F(Chip8Test, Opcode7xkkAddsImmediateToRegister) {
    chip8.writeRegister(1, 10);

    chip8.writeMemory(Chip8::StartAddress, 0x71);
    chip8.writeMemory(Chip8::StartAddress + 1, 5);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 15);
}

TEST_F(Chip8Test, Opcode7xkkWrapsOnOverflow) {
    chip8.writeRegister(1, 250);

    chip8.writeMemory(Chip8::StartAddress, 0x71);
    chip8.writeMemory(Chip8::StartAddress + 1, 10);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 4);
}

TEST_F(Chip8Test, Opcode8xy0CopiesRegister) {
    chip8.writeRegister(1, 0x11);
    chip8.writeRegister(2, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x20);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0xAB);
}

TEST_F(Chip8Test, Opcode8xy0DoesNotModifySourceRegister) {
    chip8.writeRegister(1, 0x11);
    chip8.writeRegister(2, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x20);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0xAB);
    EXPECT_EQ(chip8.registers()[2], 0xAB);
}

TEST_F(Chip8Test, Opcode8xy1PerformsBitwiseOr) {
    chip8.writeRegister(1, 0b10100000);
    chip8.writeRegister(2, 0b00001010);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x21);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b10101010);
}

TEST_F(Chip8Test, Opcode8xy2PerformsBitwiseAnd) {
    chip8.writeRegister(1, 0b10101010);
    chip8.writeRegister(2, 0b11001100);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x22);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b10001000);
}

TEST_F(Chip8Test, Opcode8xy3PerformsBitwiseXor) {
    chip8.writeRegister(1, 0b10101010);
    chip8.writeRegister(2, 0b11001100);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x23);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b01100110);
}

TEST_F(Chip8Test, Opcode8xy4AddsRegistersWithoutCarry) {
    chip8.writeRegister(1, 20);
    chip8.writeRegister(2, 30);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x24);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 50);
    EXPECT_EQ(chip8.registers()[0xF], 0);
}

TEST_F(Chip8Test, Opcode8xy4AddsRegistersWithCarry) {
    chip8.writeRegister(1, 200);
    chip8.writeRegister(2, 100);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x24);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 44);
    EXPECT_EQ(chip8.registers()[0xF], 1);
}

TEST_F(Chip8Test, Opcode8xy5SubtractsRegistersWithoutBorrow) {
    chip8.writeRegister(1, 20);
    chip8.writeRegister(2, 10);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x25);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 10);
    EXPECT_EQ(chip8.registers()[0xF], 1);
}

TEST_F(Chip8Test, Opcode8xy5SubtractsRegistersWithBorrow) {
    chip8.writeRegister(1, 10);
    chip8.writeRegister(2, 20);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x25);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 246);
    EXPECT_EQ(chip8.registers()[0xF], 0);
}

TEST_F(Chip8Test, Opcode8xy6ShiftsRightEvenValue) {
    chip8.writeRegister(1, 0b10101010);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x26);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b01010101);
    EXPECT_EQ(chip8.registers()[0xF], 0);
}

TEST_F(Chip8Test, Opcode8xy6ShiftsRightOddValue) {
    chip8.writeRegister(1, 0b10101011);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x26);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b01010101);
    EXPECT_EQ(chip8.registers()[0xF], 1);
}

TEST_F(Chip8Test, Opcode8xy7SubtractsWithoutBorrow) {
    chip8.writeRegister(1, 10);
    chip8.writeRegister(2, 20);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x27);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 10);
    EXPECT_EQ(chip8.registers()[0xF], 1);
}

TEST_F(Chip8Test, Opcode8xy7SubtractsWithBorrow) {
    chip8.writeRegister(1, 20);
    chip8.writeRegister(2, 10);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x27);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 246);
    EXPECT_EQ(chip8.registers()[0xF], 0);
}

TEST_F(Chip8Test, Opcode8xyEShiftsLeftWithoutCarry) {
    chip8.writeRegister(1, 0b01101010);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x2E);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b11010100);
    EXPECT_EQ(chip8.registers()[0xF], 0);
}

TEST_F(Chip8Test, Opcode8xyEShiftsLeftWithCarry) {
    chip8.writeRegister(1, 0b10101010);

    chip8.writeMemory(Chip8::StartAddress, 0x81);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x2E);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 0b01010100);
    EXPECT_EQ(chip8.registers()[0xF], 1);
}

TEST_F(Chip8Test, Opcode9xy0SkipsWhenRegistersDiffer) {
    chip8.writeRegister(1, 0xAA);
    chip8.writeRegister(2, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x91);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x20);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 4);
}

TEST_F(Chip8Test, Opcode9xy0DoesNotSkipWhenRegistersEqual) {
    chip8.writeRegister(1, 0xAB);
    chip8.writeRegister(2, 0xAB);

    chip8.writeMemory(Chip8::StartAddress, 0x91);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x20);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, OpcodeAnnnLoadsAddressIntoIndexRegister) {
    chip8.writeMemory(Chip8::StartAddress, 0xA4);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x56);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.indexRegister(), 0x456);
}

TEST_F(Chip8Test, OpcodeBnnnJumpsToAddressPlusV0) {
    chip8.writeRegister(0, 0x10);

    chip8.writeMemory(Chip8::StartAddress, 0xB4);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x56);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), 0x466);
}

TEST_F(Chip8Test, OpcodeBnnnUsesZeroOffsetWhenV0IsZero) {
    chip8.writeRegister(0, 0);

    chip8.writeMemory(Chip8::StartAddress, 0xB4);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x56);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), 0x456);
}

TEST_F(Chip8Test, OpcodeDxynDrawsSprite) {
    chip8.writeRegister(0, 0);  // x
    chip8.writeRegister(1, 0);  // y

    chip8.setIndexRegister(0x300);
    chip8.writeMemory(0x300, 0xF0);

    chip8.writeMemory(Chip8::StartAddress, 0xD0);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x11);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.display()[0], 1);
    EXPECT_EQ(chip8.display()[1], 1);
    EXPECT_EQ(chip8.display()[2], 1);
    EXPECT_EQ(chip8.display()[3], 1);
}

TEST_F(Chip8Test, OpcodeDxynSetsDrawFlag) {
    chip8.writeRegister(0, 0);
    chip8.writeRegister(1, 0);

    chip8.setIndexRegister(0x300);
    chip8.writeMemory(0x300, 0xF0);

    chip8.writeMemory(Chip8::StartAddress, 0xD0);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x11);

    chip8.cpuCycle();

    EXPECT_TRUE(chip8.drawFlag());
}

TEST_F(Chip8Test, OpcodeDxynDoesNotSetCollisionFlagWhenNoCollision) {
    chip8.writeRegister(0, 0);
    chip8.writeRegister(1, 0);

    chip8.setIndexRegister(0x300);
    chip8.writeMemory(0x300, 0xF0);

    chip8.writeMemory(Chip8::StartAddress, 0xD0);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x11);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[0xF], 0);
}

TEST_F(Chip8Test, OpcodeDxynSetsCollisionFlag) {
    chip8.writeRegister(0, 0);
    chip8.writeRegister(1, 0);

    chip8.setIndexRegister(0x300);
    chip8.writeMemory(0x300, 0xF0);

    chip8.writeMemory(0x200, 0xD0);
    chip8.writeMemory(0x201, 0x11);

    chip8.writeMemory(0x202, 0xD0);
    chip8.writeMemory(0x203, 0x11);

    chip8.cpuCycle();
    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[0xF], 1);
}

TEST_F(Chip8Test, OpcodeDxynUsesXorDrawing) {
    chip8.writeRegister(0, 0);
    chip8.writeRegister(1, 0);

    chip8.setIndexRegister(0x300);
    chip8.writeMemory(0x300, 0xF0);

    chip8.writeMemory(0x200, 0xD0);
    chip8.writeMemory(0x201, 0x11);

    chip8.writeMemory(0x202, 0xD0);
    chip8.writeMemory(0x203, 0x11);

    chip8.cpuCycle();
    chip8.cpuCycle();

    EXPECT_EQ(chip8.display()[0], 0);
    EXPECT_EQ(chip8.display()[1], 0);
    EXPECT_EQ(chip8.display()[2], 0);
    EXPECT_EQ(chip8.display()[3], 0);
}

TEST_F(Chip8Test, OpcodeDxynWrapsHorizontally) {
    chip8.writeRegister(0, 63);
    chip8.writeRegister(1, 0);

    chip8.setIndexRegister(0x300);
    chip8.writeMemory(0x300, 0xF0);

    chip8.writeMemory(0x200, 0xD0);
    chip8.writeMemory(0x201, 0x11);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.display()[63], 1);
    EXPECT_EQ(chip8.display()[0], 1);
    EXPECT_EQ(chip8.display()[1], 1);
    EXPECT_EQ(chip8.display()[2], 1);
}

TEST_F(Chip8Test, OpcodeEx9ESkipsWhenKeyIsPressed) {
    chip8.writeRegister(1, 0xA);

    chip8.keypad()[0xA] = 1;

    chip8.writeMemory(Chip8::StartAddress, 0xE1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x9E);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 4);
}

TEST_F(Chip8Test, OpcodeEx9EDoesNotSkipWhenKeyIsNotPressed) {
    chip8.writeRegister(1, 0xA);

    chip8.keypad()[0xA] = 0;

    chip8.writeMemory(Chip8::StartAddress, 0xE1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x9E);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, OpcodeExA1SkipsWhenKeyIsNotPressed) {
    chip8.writeRegister(1, 0xA);

    chip8.keypad()[0xA] = 0;

    chip8.writeMemory(Chip8::StartAddress, 0xE1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xA1);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 4);
}

TEST_F(Chip8Test, OpcodeExA1DoesNotSkipWhenKeyIsPressed) {
    chip8.writeRegister(1, 0xA);

    chip8.keypad()[0xA] = 1;

    chip8.writeMemory(Chip8::StartAddress, 0xE1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0xA1);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, OpcodeFx07LoadsDelayTimerIntoRegister) {
    chip8.setDelayTimer(42);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x07);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 42);
}

TEST_F(Chip8Test, OpcodeFx15LoadsRegisterIntoDelayTimer) {
    chip8.writeRegister(1, 42);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x15);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.delayTimer(), 42);
}

TEST_F(Chip8Test, OpcodeFx0AStoresPressedKeyInRegister) {
    chip8.keypad()[5] = 1;

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x0A);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[1], 5);
    EXPECT_EQ(chip8.programCounter(), Chip8::StartAddress + 2);
}

TEST_F(Chip8Test, OpcodeFx18LoadsRegisterIntoSoundTimer) {
    chip8.writeRegister(1, 42);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x18);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.soundTimer(), 42);
}

TEST_F(Chip8Test, OpcodeFx1EAddsRegisterToIndexRegister) {
    chip8.setIndexRegister(100);
    chip8.writeRegister(1, 50);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x1E);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.indexRegister(), 150);
}

TEST_F(Chip8Test, OpcodeFx29LoadsSpriteAddressForZero) {
    chip8.writeRegister(1, 0);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x29);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.indexRegister(), Chip8::FontStartAddress);
}

TEST_F(Chip8Test, OpcodeFx29LoadsSpriteAddressForHexDigitA) {
    chip8.writeRegister(1, 0xA);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x29);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.indexRegister(), Chip8::FontStartAddress + (10 * 5));
}

TEST_F(Chip8Test, OpcodeFx29LoadsSpriteAddressForHexDigitF) {
    chip8.writeRegister(1, 0xF);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x29);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.indexRegister(), Chip8::FontStartAddress + (15 * 5));
}

TEST_F(Chip8Test, OpcodeFx33StoresBCDRepresentation) {
    chip8.setIndexRegister(300);
    chip8.writeRegister(1, 234);

    chip8.writeMemory(Chip8::StartAddress, 0xF1);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x33);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.memory()[300], 2);
    EXPECT_EQ(chip8.memory()[301], 3);
    EXPECT_EQ(chip8.memory()[302], 4);
}

TEST_F(Chip8Test, OpcodeFx55StoresRegistersInMemory) {
    chip8.setIndexRegister(300);

    chip8.writeRegister(0, 10);
    chip8.writeRegister(1, 20);
    chip8.writeRegister(2, 30);

    chip8.writeMemory(Chip8::StartAddress, 0xF2);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x55);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.memory()[300], 10);
    EXPECT_EQ(chip8.memory()[301], 20);
    EXPECT_EQ(chip8.memory()[302], 30);
}

TEST_F(Chip8Test, OpcodeFx65LoadsRegistersFromMemory) {
    chip8.setIndexRegister(300);

    chip8.writeMemory(300, 10);
    chip8.writeMemory(301, 20);
    chip8.writeMemory(302, 30);

    chip8.writeMemory(Chip8::StartAddress, 0xF2);
    chip8.writeMemory(Chip8::StartAddress + 1, 0x65);

    chip8.cpuCycle();

    EXPECT_EQ(chip8.registers()[0], 10);
    EXPECT_EQ(chip8.registers()[1], 20);
    EXPECT_EQ(chip8.registers()[2], 30);
}