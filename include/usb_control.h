//
// Created by rosenberg on 11.10.2025.
//

#pragma once
#include <hidapi/hidapi.h>
#include <cstdint>
#include <cstddef>

void write_hid_report_to_device(hid_device *dev, std::uint8_t cmd[65], size_t cmd_size);