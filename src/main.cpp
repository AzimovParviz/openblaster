//
// Created by rosenberg on 11.10.2025.
//
#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>
#include <cstdio>
#include <getopt.h>
#include <unistd.h>
#include <hidapi/hidapi.h>
#include <json-c/json.h>
#include "eq_control.h"
#include "globals.h"
#include "led_control.h"
#include "led_control_qt.h"
#include "parse_eq_preset.h"

int main(int argc, char *argv[]) {
    int r = 0, g = 0, b = 0;
    json_object *eq_preset = nullptr;

    static struct option long_options[] = {
        {"ui",     no_argument,       0, 'u'},
        {"verbose", no_argument,      0, 'v'},
        {0, 0, 0, 0}
    };

    int opt;
	bool show_ui = false;
    while ((opt = getopt_long(argc, argv, "r:g:b:e:v", long_options, 0)) != -1) {
        switch (opt) {
            case 'r':
                r = atoi(optarg);
                rgb_flag = 1;
                break;
            case 'g':
                g = atoi(optarg);
                rgb_flag = 1;
                break;
            case 'b':
                b = atoi(optarg);
                rgb_flag = 1;
                break;
            case 'e':
                eq_preset = json_object_from_file(optarg);
                if (!eq_preset) {
                    fprintf(stderr, "json parsing error: %s", json_util_get_last_err());
                    fprintf(stderr, "EQ preset %s: file not found", optarg);
                } else {
                    eq_flag = 1;
                }
                break;
            case 'v':
                verbose_flag = 1;
                break;
            case 'u':
                show_ui = true;
                break;
            case '?':
                fprintf(stderr, "Usage: %s [--ui] [--verbose] [-r,g,b int value] [-e /path/to/json]\n",
                        argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    if (show_ui) {
        QApplication app(argc, argv);
        QQmlApplicationEngine engine;
        
        // Register LedControl class
        qmlRegisterType<LedControl>("LedControl", 1, 0, "LedControl");
        
        // Create instance and expose to QML
        LedControl *ledControl = new LedControl(&engine);
        engine.rootContext()->setContextProperty("ledControl", ledControl);
        
        engine.load(QUrl("qrc:/UI/main.qml"));
        
        if (engine.rootObjects().isEmpty()) {
            return -1;
        }
        
        return app.exec();
    }
    float speaker_eq_vals[10] = {0};
    float speaker_preamp = 0.0f;
    float phone_eq_vals[10] = {0};
    float phone_preamp = 0.0f;
    if (eq_flag) {
        parse_eq_preset(eq_preset, speaker_eq_vals, phone_eq_vals, &speaker_preamp, &phone_preamp);
    }
    const int res = hid_init();
    if (res != 0) {
        printf("Failed to initialize hidapi\n");
        return 1;
    }

    hid_device *sbg6 = hid_open(VID, PID, SN);
    // TODO: if color change command, send it 3 times to assure it works. Check the wireshark scan to see what the inbetween packets did
    if (sbg6 != nullptr) {
        if (rgb_flag) {
            change_led_static(sbg6, r, g, b);
        }
        if (eq_flag) {
            change_eq(sbg6, speaker_eq_vals, phone_eq_vals, speaker_preamp, phone_preamp);
        }
    } else {
        printf("Device not found error: %ls\n", hid_error(nullptr));
    }

    hid_exit();

    return 0;
}
