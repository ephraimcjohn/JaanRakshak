#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <math.h>
Adafruit_BMP280 bmp;
//water sensor
#define power_pin 27
#define signal_pin 36
int value = 0;
// accelerometer
#define xout 32
#define yout 35
#define zout 34
#define SOUND_SPEED 0.034
#define CM_TO_INCH 0.393701
const int x_out = xout;
const int y_out = yout;
const int z_out = zout;
double roll,pitch,yaw;
//ultrasonic sensor
const int trigPin = 13;
const int echoPin = 14;
long duration;
float distanceCm;
float distanceInch;

void setup() {
  Serial.begin(9600);
  analogSetAttenuation(ADC_11db);
  pinMode(power_pin, OUTPUT); 
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  digitalWrite(power_pin,LOW);
  while ( !Serial ) delay(100);
  Serial.println(F("BMP280 test"));
  unsigned status;
  //status = bmp.begin(BMP280_ADDRESS_ALT, BMP280_CHIPID);
  status = bmp.begin(0x76);
  if (!status) {
  Serial.println(F("Could not find a valid BMP280 sensor, check wiring or "
  "try a different address!"));
  while (1) delay(10);
}

/* Default settings from datasheet. */
bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, /* Operating Mode. */
Adafruit_BMP280::SAMPLING_X2, /* Temp. oversampling */
Adafruit_BMP280::SAMPLING_X16, /* Pressure oversampling */
Adafruit_BMP280::FILTER_X16, /* Filtering. */
Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */
}

void loop() {
  //water sensor
  digitalWrite(power_pin,HIGH);
  delay(10);
  value = analogRead(signal_pin);
  digitalWrite(power_pin,LOW);
  Serial.print("The water sensor value is: ");
  Serial.println(value);
  // bmp280
  Serial.print(F("Temperature = "));
  Serial.print(bmp.readTemperature());
  Serial.println(" *C");

  Serial.print(F("Pressure = "));
  Serial.print(bmp.readPressure());
  Serial.println(" Pa");

  Serial.print(F("Approx altitude = "));
  Serial.print(bmp.readAltitude(1013.25));
  Serial.println(" m");
  Serial.println();
  // accelerometer
  int x_value = analogRead(x_out);
  int y_value = analogRead(y_out);
  int z_value = analogRead(z_out);
  Serial.print("x = ");
  Serial.print(x_value);
  Serial.print("\t\t");

  Serial.print("y = ");
  Serial.print(y_value);
  Serial.print("\t\t");

  Serial.print("z = ");
  Serial.print(z_value);
  Serial.print("\t\t");
  double x_g_value = ( ( ( (double)(x_value * 3.3)/4096) - 1.65 ) / 0.330 ); /* Acceleration in x-direction in g units */
  double y_g_value = ( ( ( (double)(y_value * 3.3)/4096) - 1.65 ) / 0.330 ); /* Acceleration in y-direction in g units */
  double z_g_value = ( ( ( (double)(z_value * 3.3)/4096) - 1.80 ) / 0.330 ); /* Acceleration in z-direction in g units */
  roll = ( ( (atan2(y_g_value,z_g_value) * 180) / 3.14 ) + 180 );
  pitch = ( ( (atan2(z_g_value,x_g_value) * 180) / 3.14 ) + 180 );
  yaw = ( ( (atan2(x_g_value,y_g_value) * 180) / 3.14 ) + 180 );
  Serial.print("Roll value");
  Serial.println(roll);
  Serial.print("Pitch value");
  Serial.println(pitch);
  Serial.print("Yaw value");
  Serial.println(yaw);

  // hc-sr04
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distanceCm = duration * SOUND_SPEED/2;
  distanceInch = distanceCm * CM_TO_INCH;
  Serial.print("Distance (cm): ");
  Serial.println(distanceCm);
  Serial.print("Distance (inch): ");
  Serial.println(distanceInch);
  delay(2000);
} 