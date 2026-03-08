//
// Created by rosenberg on 11.10.2025.
//

#include "led_control_qt.h"
#include <hidapi/hidapi.h>
#include <QDebug>
#include "raw_cmd.h"
#include "usb_control.h"
#include "globals.h"
#include "led_control.h"

LedControl::LedControl(QObject *parent) : QObject(parent) {}

void LedControl::setLedColor(int r, int g, int b) {
    std::uint8_t led_cmd[65];
    const RAW_CMD led_cmd_type = RAW_CMD::FeatureControl;
    build_raw_cmd(led_cmd, 65, led_cmd_type, 0x09);
    set_led_color_static(led_cmd, r, g, b);
    hid_device *dev = hid_open(VID, PID, SN);
    if (dev != nullptr) {
        write_hid_report_to_device(dev, led_cmd, sizeof(led_cmd));
        hid_close(dev);
        qDebug() << "LED color set to:" << r << g << b;
    } else {
        qDebug() << "Failed to open HID device";
    }
}
