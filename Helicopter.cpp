#include <iostream>
#include <windows.h>
#include "Parse.h"
#include "engine.h"

using namespace std;

int main() {
    Parse parser;
    Helicopter heli;

    cout << "Helicopter engine running..." << endl;
    cout << "Controls: [WASD] to Move, [F/V] for Lift, [Q/E] for Yaw" << endl;
    cout << "Hold Lift [F] to start the engine!" << endl;

    float dt = 0.05f;

    while (true) {
        bool keyF = GetAsyncKeyState('F') & 0x8000;
        bool keyV = GetAsyncKeyState('V') & 0x8000;
        bool keyQ = GetAsyncKeyState('Q') & 0x8000;
        bool keyE = GetAsyncKeyState('E') & 0x8000;
        bool keyW = GetAsyncKeyState('W') & 0x8000;
        bool keyA = GetAsyncKeyState('A') & 0x8000;
        bool keyS = GetAsyncKeyState('S') & 0x8000;
        bool keyD = GetAsyncKeyState('D') & 0x8000;

        parser.UpdateInput(keyF, keyV, keyQ, keyE, keyW, keyA, keyS, keyD);

        heli.UpdatePhysics(parser.client_input, dt);

        heli.PrintDiagnostics();

        Sleep((int)(dt * 1000));
    }

    return 0;
}
