#include <cassert>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <wiringPi.h>
#include "StepperMotor.hpp"

using namespace std;

// Switching sequence for the 28BYJ48 (=> clockwise)
static const unsigned SEQUENCE[8][4] = { {1, 0, 0, 0},
                                         {1, 1, 0, 0},
                                         {0, 1, 0, 0},
                                         {0, 1, 1, 0},
                                         {0, 0, 1, 0},
                                         {0, 0, 1, 1},
                                         {0, 0, 0, 1},
                                         {1, 0, 0, 1} };

// Step angle / gear reduction ratio (5.625 / 63.68395)
static const float stepAngle = 0.0883268076179f;

StepperMotor::StepperMotor() {
    running = false;
    threshold = 0;
    current_pos = 0;
    sequence.resize(8);
    for(unsigned i = 0; i < sequence.size(); i++)
        sequence.at(i).resize(4);
    for(unsigned i = 0; i < sequence.size(); i++)
        for(unsigned j = 0; j < sequence.at(i).size(); j++)
            sequence.at(i).at(j) = SEQUENCE[i][j];
    wiringPiSetup();

    // GPIO 17, GPIO 18, GPIO 27, GPIO 22
    setGPIOutputs(0, 1, 2, 3);
}


unsigned StepperMotor::getSteps(unsigned angle) const {
    return (unsigned) roundf(angle / stepAngle);
}


// Sets the GPIO outputs needed by inputs of the stepper motor driver (ULN003APG)
// For more details concerning the wiringPi GPIO table conversion refere here:
// http://wiringpi.com/pins/
void StepperMotor::setGPIOutputs(unsigned in1, unsigned in2, unsigned in3, unsigned in4) {
    this->in1 = in1;
    pinMode(in1, OUTPUT);
    this->in2 = in2;
    pinMode(in2, OUTPUT);
    this->in3 = in3;
    pinMode(in3, OUTPUT);
    this->in4 = in4;
    pinMode(in4, OUTPUT);
}


// Sets a maximum threshold angle for the motor movement
void StepperMotor::setThreshold(unsigned threshold) {
    assert(threshold < 180);
    this->threshold = threshold;
}

// Runs the stepper motor
// direction: 1 -> clockwise, -1 -> counterclockwise
// speed: from 20% (minimum speed) to 100% (maximum speed)
void StepperMotor::run(int direction, unsigned angle, unsigned speed) {
    float td;
    unsigned nsteps, count, ndegrees;

    running = true;

    // Check the direction and angle values
    assert(direction == 1 || direction == -1);
    assert(angle <= 360);

    // Check the speed value (5 speed modes allowed)
    switch(speed) {
        case(20): break;
        case(40): break;
        case(60): break;
        case(80): break;
        case(100): break;
        default: return;
    }

    // Delay between each step of the switching sequence (microseconds)
    td = (5 * 100 / (float) speed) * 1000;

    // Set the right number of steps to do
    if(abs(current_pos + direction * angle) > threshold && threshold != 0)
        ndegrees = threshold - direction * current_pos;
    else ndegrees = angle;

    nsteps = getSteps(ndegrees);

    if(direction == -1)
        reverse(sequence.begin(), sequence.end());

    count = 0;
    for(unsigned i = 0; i < nsteps; i++) {
        if(count == 8)
            count = 0;

        if(sequence.at(count).at(0) == 1)
            digitalWrite(in1, HIGH);
        else digitalWrite(in1, LOW);

        if(sequence.at(count).at(1) == 1)
            digitalWrite(in2, HIGH);
        else digitalWrite(in2, LOW);

        if(sequence.at(count).at(2) == 1)
            digitalWrite(in3, HIGH);
        else digitalWrite(in3, LOW);

        if(sequence.at(count).at(3) == 1)
            digitalWrite(in4, HIGH);
        else digitalWrite(in4, LOW);

        count++;
        delayMicroseconds(td); // minimum delay 5ms, maximum delay 25ms
    }

    // Cleanup...
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);

    // Reverse again to restore the original vector
    if(direction == -1)
        reverse(sequence.begin(), sequence.end());

    // Update the state
    this->nsteps += nsteps;
    current_pos += direction * ndegrees;
    running = false;
}

void StepperMotor::wait(unsigned milliseconds) const {
    delay(milliseconds);
}
