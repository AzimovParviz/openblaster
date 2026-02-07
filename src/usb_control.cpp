//
// Created by rosenberg on 11.10.2025.
//

#include "usb_control.h"
#include <cstdio>

void write_hid_report_to_device(hid_device *dev, std::uint8_t cmd[65], std::size_t cmd_size)
{
    for (int i = 0; i < 65; i++) {
        printf("%x", cmd[i]);
    }
    printf("Writing HID report to the device: %d\n", hid_write(dev, cmd, cmd_size));
    printf("Errors: %ls\n", hid_read_error(dev));
    // Will show errors from the underlying macOS IOKit
    printf("error: %ls\n", hid_error(dev));
}