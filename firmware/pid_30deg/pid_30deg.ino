//---------------------LIBRARIES---------------------------// 
/*
  Download the ESC library here: https://github.com/RB-ENantel/RC_ESC/ 
*/ 
#include "ESC.h"
//---------------------ESC SETTINGS-----------------------// 
#define SPEED_MIN (700)                                  // Set the Minimum Speed Setting of the ESC
#define SPEED_MAX (1800)                                  // Set the Maximum Speed Setting of the ESC

ESC myESC (9, SPEED_MIN, SPEED_MAX, 500);                 // Initialize ESC (ESC PIN, Minimum Value, Maximum Value, Default Speed)
int oESC;                                                 // Variable for the speed sent to the ESC
int max_control = 1800;
int min_control = 700;
/*
  The variables and ports defined below are to guide you when writing the code, but feel free to change or add/delete as nessecary. 
*/ 


//---------------------ENCODER PORTS----------------------// 
int val;
#define outputA 3                                         // Define Encoder output A to Digital Pin 6 on Arduino Uno 
#define outputB 7                                         // Define Encoder output B to Digital Pin 7 on Arduino Uno
#define NUMPULSES 1024  
int counter = 0;                                       // Define the number of pulses on Encoder resolution (enter twice the amount of pulses on datasheet)
//int encoder0PinALast = LOW;                               // Past state of the encoder output
//int n = LOW;
                                  

//---------------------TIMER VARIABLES---------------------//

long t_now = 0;
long t_last_print = 0;
long t_last_PID = 0;
int T_sample = 15;                                        // sample time in milliseconds (ms)
int T_print = 100;                                       // sample print to monitor time in milliseconds (ms)


//---------------------PID VARIABLES----------------------//
// Define variables for the output of the encoder(sensed_output), angle output of the encoder(sensed_output converted to angle), and error w.r.t the setpoint

double sensed_output, error, sensed_angle;                




// Define variables for total error over time, previous error in the last sampling time interval, control signal, and limitations to the controller
double setpoint_angle =30; 
double setpoint = setpoint_angle * NUMPULSES/360;
long total_error =0;
double last_error=0;
long control_signal; 
 




// ==================INSERT DESIRED SETPOINT ANGLE HERE================== //

// ==================INSERT CONTROL GAINS HERE=========== 
double Kp = 9.1;    // ↓ من 1.4 (تقليل التجاوزات)
double Ki = 0.036;  // ↓ من 0.025 (منع التراكم الزائد)
double Kd = 585;
// double Kp2 = 5;    // ↓ من 1.4 (تقليل التجاوزات)
// double Ki2 = 0.0365;  // ↓ من 0.025 (منع التراكم الزائد)
// double Kd2 = 200;
double output_Kp = 0;
double output_Ki = 0;
double output_Kd = 0;
double output = 0;
double angle = 0.0;

void setup() {
  /* 
    Setup function to initialize serial plotter/monitor, initialize origin of encoder, 
    arm ESC driver, and to initialize propeller by ramping up and down
  */ 



  //time_45 = millis();   //pinMode (outputA, INPUT);
  attachInterrupt(digitalPinToInterrupt(3),encoder_read,FALLING);
  pinMode (outputB, INPUT);// Propeller speed to ramp up and down to check functionality
  Serial.begin(9600);
  //encoder0PinALast = digitalRead(outputA);                        // Reads the initial state of the outputA 
  myESC.arm();                                             // Send the Arm value so the ESC will be ready to take commands
  Serial.println("Setting up....");
  //delay(2500);                                              // Wait for a while
  Serial.println("Testing Moter Function...");
  //rampUpDown();      
  Serial.println("Begin Main Loop!");
  Serial.println("============================");
  Serial.println("Press Anything to begin");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////MAIN LOOP///////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
void loop() {
  /* 
    Main loop of the project. 
    1. Read Encoder
    2. Implement PID control
    3. Send control signal to motor
    4. Print sensed angle with respect to the setpoint
  */
// Read the encoder 
//encoder_read();

// Take the magnitude of the encoder output (accounting for CW or CCW rotation)
// sensed_output = abs(counter);
 

sensed_output = counter;

 while(Serial.available() < 1)
  {
  }
 
// Implement PID control
PID_Control();

//Print Control Signal

// Write control signal to motor
 myESC.speed(control_signal);  

print_results();
}

void encoder_read() {
  /* 
    STUDENTS TO ANSWER
    Function to count the number of pulses from the encoder output. 
    Must count at least 2 count per pulse, which would give you 1200 count per rotation.  
    *****DO NOT USE INTERUPTS TO READ ENCODER, IT COULD INTERFERE WITH THE CONTROLLER CALCULATIONS, USE IT AT YOUR OWN RISK*****  
  */ 
  // ==================INSERT ENCODER ALGORITHM HERE ==================== //
//  n = digitalRead(outputA);
//   if (encoder0PinALast != n ) {
//     if (digitalRead(outputB) != n) {
//       counter = counter -1;
//     } else {
//       counter = counter +1;
//     }
//   }
//   encoder0PinALast = n;
  if(digitalRead(7)>0)
    counter++;
    else{
      counter--;
      }

  // ==================INSERT ENCODER ALGORITHM HERE ==================== //
}
////////////// for mpu6050///////////////////////////////


void PID_Control() {
    // ==================INSERT CONTROL ALGORITHM HERE ==================== //
  t_now = millis();                  // returns the number of milliseconds passed since the Arduino started running the program
  if (t_now - t_last_PID >= 15){      // if the elapsed time is greater than the sampling time, time to send control signal
    t_last_PID = t_now;
    // ==================INSERT CONTROL ALGORITHM HERE ==================== //

    sensed_output = counter;
    sensed_angle = sensed_output / 1024 * 360.0;
    error = setpoint_angle - sensed_angle;
    total_error += (error + last_error) / 2 * T_sample; // integrate the lastest error into total error for Pi
    if(error>0 && setpoint_angle==30){
    output_Kp = Kp * error;
    output_Ki = Ki * total_error;
    output_Kd = Kd * (error - last_error) / T_sample;
    output = output_Kp + output_Ki + output_Kd;
    control_signal = output;
    // control_signal = 700+output;
    control_signal = constrain(output, min_control, max_control);
    }
    // else if(setpoint_angle==45){
      
    // output_Kp = Kp2 * error;
    // output_Ki = Ki2 * total_error;
    // output_Kd = Kd2 * (error - last_error) / T_sample;
    // output = output_Kp + output_Ki + output_Kd;
    // control_signal = output;
    // // control_signal = 700+output;
    // control_signal = constrain(output, min_control, max_control);
    // }
    else{
    output_Kp = 0;
    output_Ki = Ki * total_error;
    output_Kd = 0;
    output = output_Kp + output_Ki + output_Kd;
    //control_signal =700+output;
    control_signal = constrain(output, min_control, max_control);
    }
   
    //
    
    last_error = error;
  }  
} 
void print_results() {
  /* 
    STUDENTS TO ANSWER
    Function to print the sensed output/angle to the setpoint every 50 ms. Use Serial plotter on Arduino to graphically plot the 
    sensed angle with respect to the setpoint angle. 

    HINT: You might want to print sensed_output to verify that the encoder is reading correctly
    HINT: You might also want to print control_signal to ensure the PID is working properly before writing it to the motor 
  */

  t_now = millis();
  if (t_now - t_last_print >= T_print){
    t_last_print = t_now;
    //  if(sensed_angle>29 && sensed_angle<31){
    // counterr++;
    // if(counterr==50){
    //    setpoint_angle=45;
    // }
    //     }
    // ==================INSERT PRINT ALGORITHM HERE ==================== //
Serial.print("Desired Angle: ");
Serial.print(setpoint_angle);
Serial.print("//Current Angle: ");
Serial.print(sensed_angle);
Serial.print("//Current Input: ");
Serial.print(control_signal);
Serial.print("====Ki: ");
Serial.print(output_Ki);
Serial.print("+Kp: ");
Serial.print(output_Kp);
Serial.print("+Kd: ");
Serial.println(output_Kd);
    // ==================INSERT PRINT ALGORITHM HERE ==================== //
    }
}
