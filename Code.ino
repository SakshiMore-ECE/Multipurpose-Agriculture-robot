#include <AFMotor.h>   //Download and Install AFMotor.h Library
#include <Servo.h>
AF_DCMotor motor2(2,MOTOR12_64KHZ); // left side wheels       
AF_DCMotor motor1(1,MOTOR12_64KHZ); // right side wheels       
AF_DCMotor motor4(4,MOTOR12_64KHZ); // cleaner motor
AF_DCMotor motor3(3,MOTOR12_64KHZ); // seed motor 
Servo servo;
int angle = 0;      // Set minimum angle 5 degree 
int servoPin = 10;   // attach servo motor to digital pin 10
int state1;
int Speed = 130; 
void setup() 
{
  Serial.begin(9600);     // set baud rate 

  motor2.setSpeed(130);   //Set Motor Speed
  motor1.setSpeed(130);   //Set Motor Speed
  motor4.setSpeed(130); 
  motor3.setSpeed(130);   //Set Motor Speed
  servo.attach(servoPin);  // set servo motor pin 
  servo.write(angle);     // input angle for servo
  delay(500);
}

void loop() 
{
    if(Serial.available() > 0)
    {  //if some date is sent, reads it and saves in state     
    state1 = Serial.read();    
    Serial.println(state1);  
    if(state1 > 10){Speed = state1;} 
    }


        if(state1 == 11){ forword(); delay(1000); }  // if the state is '11'  motor will go forward
        else if(state1 == 22){backword();delay(1000);}  // if the state is '22' the motor will Reverse
        else if(state1 == 33){turnLeft();delay(1000);}  // if the state is '33' the motor will turn left
        else if(state1 == 44){turnRight();delay(1000);} // if the state is '44' the motor will turn right
        else if(state1 == 55){Stop();  }     // if the state is '55' the motor will Stop
        //else if(state1 == 66){turnLeft();delay(1000); }   //if the state is '66' the motor turn right when command given from voice 
        //else if(state1 == 77){turnRight();delay(1000);}  //if the state is '77' the motor turn right when command given from voice 
        else if (state1 == 45){ motor3.run(FORWARD); delay(1000);} //Servo motor down
        else if (state1 == 46){ motor3.run(RELEASE); delay(1000); }//servo motor up
        else if (state1 == 47){motor4.run(FORWARD); delay(1000);}//  cleaner motor on
        else if (state1 == 48){motor4.run(RELEASE);delay(1000); }//cleaner motor off
      
}

void forword() 
{
    motor2.run(FORWARD); // move in forward direction
    motor1.run(FORWARD); 
    motor4.run(FORWARD);
}

void backword()
{
    motor2.run(BACKWARD); // move in backward direction 
    motor1.run(BACKWARD); 
    motor4.run(FORWARD); 
}

void turnRight()
{
    motor2.run(FORWARD); // move in right direction
   // motor1.run(BACKWARD); 
    motor4.run(FORWARD);
}

void turnLeft()
{
    //motor2.run(BACKWARD); // move in left direction 
    motor1.run(FORWARD); 
    motor4.run(FORWARD); 
}

void Stop()
{
    motor2.run(RELEASE); // stop 
    motor1.run(RELEASE);
    motor4.run(RELEASE);
}

