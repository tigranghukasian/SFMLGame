#pragma once

class Countdown
{
//variables
private:
    float timer = 0.0f;
    float cooldown = 3.f;
    
    
//constdest
public:
    Countdown();
    Countdown(float cooldown);
//functions
public: 
    void update(float deltaTime);
    bool isFinished();
    void Finish();
    
    
};
