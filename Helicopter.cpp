#include <iostream>
#include <windows.h>
#include "engine.h" 

using namespace std;

int main() {
    Parse parser;

    cout << "Helicopter engine running..." << endl;
    cout << "Lift: [F] / [V]   Yaw: [Q] / [E]" << endl;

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

        parser.PrintStatus();

        Sleep(50);
    }

    return 0;
}