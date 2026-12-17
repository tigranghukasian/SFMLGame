#include "Countdown.h"

#include <iostream>
#include <ostream>

Countdown::Countdown()
{
}

Countdown::Countdown(float cooldown)
{
    this->cooldown = cooldown;
}

void Countdown::update(float deltaTime)
{
    timer += deltaTime;
    
}

bool Countdown::isFinished()
{
    return timer >= cooldown;
}

void Countdown::Finish()
{
    
    timer = 0;
}
