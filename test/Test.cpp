#include <wiringPi.h>
#include "StepperMotor.hpp"

using namespace std;

int main() {
    StepperMotor sm;
    sm.run(1, 90, 100);
    delay(2000);
    sm.run(-1, 90, 80);
    delay(1000);
    sm.setThreshold(90);

    // It saturates at +90 degrees
    sm.run(1, 180, 100);
    delay(1000);

    // It saturates at -90 degrees
    sm.run(-1, 270, 60);

    return 0;
}
