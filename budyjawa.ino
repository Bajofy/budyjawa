#include <AFMotor.h>
#include <Servo.h>

// Stecu setup
#define NOTE_B0 31
#define NOTE_C1 33
#define NOTE_CS1 35
#define NOTE_D1 37
#define NOTE_DS1 39
#define NOTE_E1 41
#define NOTE_F1 44
#define NOTE_FS1 46
#define NOTE_G1 49
#define NOTE_GS1 52
#define NOTE_A1 55
#define NOTE_AS1 58
#define NOTE_B1 62
#define NOTE_C2 65
#define NOTE_CS2 69
#define NOTE_D2 73
#define NOTE_DS2 78
#define NOTE_E2 82
#define NOTE_F2 87
#define NOTE_FS2 93
#define NOTE_G2 98
#define NOTE_GS2 104
#define NOTE_A2 110
#define NOTE_AS2 117
#define NOTE_B2 123
#define NOTE_C3 131
#define NOTE_CS3 139
#define NOTE_D3 147
#define NOTE_DS3 156
#define NOTE_E3 165
#define NOTE_F3 175
#define NOTE_FS3 185
#define NOTE_G3 196
#define NOTE_GS3 208
#define NOTE_A3 220
#define NOTE_AS3 233
#define NOTE_B3 247
#define NOTE_C4 262
#define NOTE_CS4 277
#define NOTE_D4 294
#define NOTE_DS4 311
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_FS4 370
#define NOTE_G4 392
#define NOTE_GS4 415
#define NOTE_A4 440
#define NOTE_AS4 466
#define NOTE_B4 494

int melody[] = {
  0,
  
  NOTE_GS3, NOTE_GS3, NOTE_GS3, NOTE_GS3,
  NOTE_F3, NOTE_F3, NOTE_F3, NOTE_DS3,
  NOTE_F3, NOTE_DS3, NOTE_CS3, NOTE_C3,
  NOTE_CS3, NOTE_DS3, 0,

  NOTE_GS3, NOTE_GS3, NOTE_GS3, NOTE_GS3,
  NOTE_F3, NOTE_F3, NOTE_F3, NOTE_G3,
  NOTE_G3, NOTE_GS3, NOTE_AS3, NOTE_GS3,
  NOTE_AS3, NOTE_C4, 0,

  NOTE_C4, NOTE_C4, NOTE_C4, NOTE_C4,
  NOTE_CS4, NOTE_CS4, NOTE_CS4, NOTE_C4,
  NOTE_AS3, 0, NOTE_AS3, NOTE_AS3,
  NOTE_AS3, NOTE_AS3, NOTE_C4, NOTE_C4,
  NOTE_C4, NOTE_AS3, NOTE_GS3, 0,

  NOTE_GS3, NOTE_GS3, NOTE_GS3, NOTE_GS3,
  NOTE_AS3, NOTE_AS3, NOTE_DS3, NOTE_DS3,
  NOTE_G3, NOTE_G3, NOTE_AS3, NOTE_G3,
  NOTE_GS3, 0,

  NOTE_C4, NOTE_C4, NOTE_DS4, NOTE_CS4,
  NOTE_F4, NOTE_DS4, NOTE_F4, NOTE_DS4,
  NOTE_CS4, NOTE_C4, NOTE_AS3, NOTE_GS3, 0,

  NOTE_GS3, NOTE_GS3, NOTE_GS3, NOTE_GS3,
  NOTE_AS3, NOTE_AS3, NOTE_DS3, NOTE_DS3,
  NOTE_DS3, NOTE_DS3, NOTE_GS3, NOTE_AS3,
  NOTE_C4, NOTE_CS4, NOTE_C4, NOTE_CS4,
  NOTE_DS4, 0,

  NOTE_DS4, NOTE_DS4, NOTE_DS4, NOTE_CS4,
  NOTE_F4, NOTE_DS4, NOTE_F4, NOTE_DS4,
  NOTE_CS4, NOTE_C4, NOTE_AS3, NOTE_GS3, 0,

  NOTE_GS3, NOTE_GS3, NOTE_GS3, NOTE_GS3,
  NOTE_AS3, NOTE_AS3, NOTE_DS3, NOTE_DS3,
  NOTE_DS3, NOTE_DS3, NOTE_C4, NOTE_AS3,
  NOTE_GS3, NOTE_GS3, NOTE_GS3, 0,
};

int noteDurations[] = {
  2,
  
  4, 4, 4, 4,
  4, 4, 4, 4,
  4, 4, 4, 4,
  4, 4, 4,

  4, 4, 4, 4,
  4, 4, 4, 4,
  4, 4, 4, 4,
  4, 4, 4,

  6, 4, 6, 4,
  4, 4, 4, 6,
  4, 4, 6, 4,
  6, 4, 4, 4,
  4, 4, 6, 4,

  6, 4, 6, 4,
  4, 4, 4, 4,
  6, 4, 2, 4,
  4, 4,

  4, 4, 4, 2,
  2, 4, 4, 4,
  4, 2, 2, 4, 4,

  5, 5, 5, 5,
  4, 4, 6, 6,
  6, 6, 5, 4,
  5, 4, 4, 4,
  4, 4,
  
  4, 4, 4, 2,
  2, 4, 4, 4,
  4, 2, 2, 4, 4,

  5, 5, 5, 5,
  4, 4, 6, 6,
  6, 6, 5, 4,
  4, 4, 4, 4,
};

// Motor setup
AF_DCMotor motor(4);  // Motor utama
AF_DCMotor jawa(3);   // Motor kedua

// Servo setup
Servo myServo;
Servo myServo2; // Servo kedua
const int servoPin = 10;
const int servoPin2 = 9; // Pin untuk servo kedua

// Ultrasonik sensor
const int trigPin = A4;
const int echoPin = A5;

// Speaker setup
const int speakerPin = A2;

// Melody variables
int currentNote = 0;
unsigned long previousMillis = 0;
int melodyInterval = 0; // Interval between notes

// Fungsi untuk membaca jarak
long readDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

void playMelody() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= melodyInterval) {
    previousMillis = currentMillis;

    if (currentNote < sizeof(melody) / sizeof(int)) {
      // Calculate the interval for the current note
      melodyInterval = 650 / noteDurations[currentNote];

      // Play the current note
      if (melody[currentNote] != 0) {
        tone(speakerPin, melody[currentNote], melodyInterval * 0.9); // Play 90% of the interval
      } else {
        noTone(speakerPin); // Rest note
      }

      currentNote++;
    } else {
 
    }
  }
}

void setup() {
  // Servo
  myServo.attach(servoPin);
  myServo2.attach(servoPin2); // Attach servo kedua
  myServo.write(0);
  myServo2.write(180); // Servo kedua juga diatur ke 0 derajat


  // Sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Speaker
  pinMode(speakerPin, OUTPUT);

  // Motor setup
  delay(3000);
  motor.setSpeed(255);
  jawa.setSpeed(255);
  motor.run(RELEASE);
  jawa.run(RELEASE);

  Serial.begin(9600);
}

void loop() {
  long distance = readDistanceCM();
  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Motor maju
  motor.run(BACKWARD);
  jawa.run(BACKWARD);

  // Check distance and control motor/servo
  if (distance <= 15) {
    // Stop the motor
    delay(2000);
    motor.run(RELEASE);
    jawa.run(RELEASE);
    delay(6000); // Wait for 2 seconds

    // Run the motor backward
    motor.run(FORWARD);
    jawa.run(FORWARD);

    // Check if distance is >= 270 cm
    while (true) {
      distance = readDistanceCM();
      Serial.print("Jarak saat mundur: ");
      Serial.print(distance);
      Serial.println(" cm");

      if (distance >= 150) {
        // Move the servo
        delay(7000);        
        motor.run(RELEASE);
        jawa.run(RELEASE);

        delay(3000);
        myServo.write(85);
        myServo2.write(90);
        delay(5000);
        myServo.detach(); 
        myServo2.detach(); 


        while (true){
          playMelody();
        } // End program
      }

      delay(500); // Small delay for sensor reading
    }
  }
  delay(500); // Small delay for sensor loop
}