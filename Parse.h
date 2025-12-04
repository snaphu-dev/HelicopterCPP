#pragma once
#include <iostream>

struct Packet {
    float longitudinal;
    float lateral;
    float vertical;
    float yaw;
    float weapon;
    float weapon1;
};

class Parse {
public:
    Packet client_input{ 0, 0, 0, 0, 0, 0 };

    void UpdateInput(bool up, bool down, bool turnLeft, bool turnRight, bool w, bool a, bool s, bool d) {

        int lift = 0;
        if (up)   lift += 1;
        if (down) lift -= 1;
        client_input.vertical = (float)lift;

        int yaw = 0;
        if (turnRight) yaw -= 1;
        if (turnLeft)  yaw += 1;
        client_input.yaw = (float)yaw;

        int throttle = 0;
        if (w) throttle += 1;
        if (s) throttle -= 1;
        client_input.longitudinal = (float)throttle;

        int strafe = 0;
        if (d) strafe += 1;
        if (a) strafe -= 1;
        client_input.lateral = (float)strafe;
    }

    void PrintStatus() {
        std::cout << "Lift: " << client_input.vertical
            << " | Yaw: " << client_input.yaw
            << " | Fwd: " << client_input.longitudinal
            << " | Strafe: " << client_input.lateral << "      \r";
    }
};