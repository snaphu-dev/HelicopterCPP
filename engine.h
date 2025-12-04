#pragma once
#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include "Parse.h"

const float PI = 3.1415926535f;

struct Vec3 {
    float x, y, z;
    Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    Vec3 operator*(float s) const { return { x * s, y * s, z * s }; }
};

float Lerp(float a, float b, float t) {
    return a + (b - a) * std::clamp(t, 0.0f, 1.0f);
}

namespace HeliConfig {
    const float TORQUE_ACCEL = 1000000.0f;
    const float MAX_TORQUE = 6000000.0f;
    const float BASE_TORQUE = 100.0f;
    const float MAX_LIFT_FORCE = 500000.0f;
    const float ROTOR_MAX_SPEED = 100.0f;
    const float ROTATIONAL_FRICTION = 1000000.0f;

    const float MAX_CYCLIC_PITCH = 35.0f * (PI / 180.0f);
    const float MAX_TAIL_TORQUE = 18000.0f;
    const Vec3 FUSELAGE_DRAG = { 25.0f, 45.0f, 2.5f };
}

class Helicopter {
private:
    float smooth_vert = 0;
    float smooth_long = 0;
    float smooth_lat = 0;

    float engine_torque = HeliConfig::BASE_TORQUE;
    float current_rpm = 0;
    bool engine_latched = false;

    Vec3 velocity = { 0, 0, 0 };

public:
    void UpdatePhysics(Packet& input, float dt) {

        smooth_vert = Lerp(smooth_vert, input.vertical, dt * 5.0f);
        smooth_long = Lerp(smooth_long, input.longitudinal, dt * 5.0f);
        smooth_lat = Lerp(smooth_lat, input.lateral, dt * 5.0f);

        if (std::abs(input.vertical) > 0.1f) engine_latched = true;

        float targetTorque = engine_latched ? HeliConfig::MAX_TORQUE : HeliConfig::BASE_TORQUE;
        float torqueRate = HeliConfig::TORQUE_ACCEL * dt;

        if (targetTorque > engine_torque)
            engine_torque = (std::min)(engine_torque + torqueRate, targetTorque);
        else if (targetTorque < engine_torque)
            engine_torque = (std::max)(engine_torque - torqueRate, HeliConfig::BASE_TORQUE);

        float rpmAlpha = engine_torque / HeliConfig::MAX_TORQUE;
        current_rpm = Lerp(current_rpm, HeliConfig::ROTOR_MAX_SPEED * rpmAlpha, dt * 2.0f);

        float collectiveAlpha = (engine_torque - HeliConfig::BASE_TORQUE) / (HeliConfig::MAX_TORQUE - HeliConfig::BASE_TORQUE);
        collectiveAlpha = std::clamp(collectiveAlpha, 0.0f, 1.0f);

        float liftForce = collectiveAlpha * HeliConfig::MAX_LIFT_FORCE * rpmAlpha;

        float tiltLong = smooth_long * HeliConfig::MAX_CYCLIC_PITCH * rpmAlpha;
        float tiltLat = smooth_lat * HeliConfig::MAX_CYCLIC_PITCH * rpmAlpha;

        Vec3 dragForce;
        dragForce.x = -velocity.x * std::abs(velocity.x) * HeliConfig::FUSELAGE_DRAG.x;
        dragForce.y = -velocity.y * std::abs(velocity.y) * HeliConfig::FUSELAGE_DRAG.y;
        dragForce.z = -velocity.z * std::abs(velocity.z) * HeliConfig::FUSELAGE_DRAG.z;

        float gravityForce = 5000.0f * 9.8f;
        float netVerticalForce = liftForce - gravityForce + dragForce.y;

        velocity.y += (netVerticalForce / 5000.0f) * dt;

        float fwdForce = liftForce * std::sin(tiltLong);
        float sideForce = liftForce * std::sin(tiltLat);

        velocity.z += ((fwdForce + dragForce.z) / 5000.0f) * dt;
        velocity.x += ((sideForce + dragForce.x) / 5000.0f) * dt;
    }

    void PrintDiagnostics() {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "ENG TQ: " << engine_torque
            << " | RPM: " << (current_rpm / HeliConfig::ROTOR_MAX_SPEED) * 100.0f << "%"
            << " | LIFT: " << (smooth_vert * 100.0f) << "%"
            << " | VEL Y: " << velocity.y << " m/s"
            << "      \r";
    }
};
