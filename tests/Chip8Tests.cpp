#include <gtest/gtest.h>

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
