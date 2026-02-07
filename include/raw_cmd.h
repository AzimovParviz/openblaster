//
// Created by rosenberg on 11.10.2025.
//
#pragma once

#include <cstdio>
#include <cstdint>
#include <cstddef>

enum class RAW_CMD : std::uint8_t {
    SetParameter = 0x12,
    FeatureControl = 0x3a // I saw 58 for the LED but I haven't seen such a value anywhere in the decompiled code
};

/*
 * 100 byte length + report ID
 */
// TODO: figure out if i want cmd_size as a separate parameter going forward
void build_raw_cmd(std::uint8_t cmd[65], size_t cmd_size, RAW_CMD command, std::uint8_t unknown_p);
