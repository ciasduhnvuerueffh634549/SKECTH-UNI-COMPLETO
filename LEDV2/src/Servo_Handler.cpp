/**
 * @file 		Servo_Handler.cpp 
 * @brief  	Lezione 1 - Gestione LED  
 */

#include "Config.h"

#ifdef USE_SERVO

//////////////////////////////////////////////////
/**
 * @brief inizializzo servo
 */
bool ServoInit (int servopin)
{
    ESP32PWM ::allocateTimer (0);
    ESP32PWM ::allocateTimer (1);
    ESP32PWM ::allocateTimer (2);
    ESP32PWM ::allocateTimer (3);

    demoServo.setPeriodHertz(50);

    demoServo.attach(servopin, 1000, 2000);

    return true;
}

//////////////////////////////////////////////////
/**
 * @brief operazione servo
 */
void ServoSetAngle(int angleDeg)
{
    if (angleDeg < ENDSTOP_LOW)
    {
        angleDeg = ENDSTOP_LOW;
    }
    if (angleDeg > ENDSTOP_HIGH)
    {
        angleDeg = ENDSTOP_HIGH;
    }
    demoServo.write(angleDeg);
}

//////////////////////////////////////////////////
/**
 * @brief testo il servo
 */
void ServoTest()
{
    for (int pos = ENDSTOP_LOW; pos < ENDSTOP_HIGH; pos++)
    {
        ServoSetAngle( pos );
        delay(30);
    }
    delay(3000);

    for (int pos = ENDSTOP_HIGH; pos >= ENDSTOP_LOW; pos--)
    {
        ServoSetAngle( pos );
        delay(30);
    }
}


#endif