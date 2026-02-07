//
// Created by rosenberg on 11.10.2025.
//
#include "globals.h"

const std::uint8_t RID = 0x00; //report id
const std::uint8_t CMD_START = 0x5a;
const std::uint8_t IDK = 0x09;
const std::uint16_t VID = 0x041e;
const std::uint16_t PID = 0x3256;
const wchar_t *SN = L"6B0046475AX";
int rgb_flag = 0;
int eq_flag = 0;
int verbose_flag = 0;