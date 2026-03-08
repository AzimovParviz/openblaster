//
// Created by rosenberg on 11.10.2025.
//
#pragma once
#include <QObject>
#include <cstdint>

class LedControl : public QObject {
    Q_OBJECT

public:
    explicit LedControl(QObject *parent = nullptr);

    Q_INVOKABLE void setLedColor(int r, int g, int b);
};
