#include "StepperMotor.hpp"

int main() {
    StepperMotor sm;

    // GPIO 17, GPIO 18, GPIO 27, GPIO 22
    sm.setGPIOutputs(0, 1, 2, 3);

    sm.run(1, 90, 100);
    sm.wait(2000);

    sm.run(-1, 90, 80);
    sm.wait(1000);

    sm.setThreshold(90);

    // It saturates at +90 degrees
    sm.run(1, 180, 100);
    sm.wait(1000);

    // It saturates at -90 degrees
    sm.run(-1, 270, 60);

    return 0;
}
