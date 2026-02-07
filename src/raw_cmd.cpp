//
// Created by rosenberg on 11.10.2025.
//
#include "raw_cmd.h"
#include <cstdio>
#include <cstring>
#include "globals.h"

void build_raw_cmd(std::uint8_t cmd[65], std::size_t cmd_size, RAW_CMD command, std::uint8_t unknown_p) {
    std::memset(cmd, 0, cmd_size);
    cmd[0] = RID;
    cmd[1] = CMD_START;
    cmd[2] = static_cast<std::uint8_t>(command);
    cmd[3] = unknown_p;
}
