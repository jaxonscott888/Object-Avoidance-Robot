int motor1pin1 = 2;
int motor1pin2 = 3;
int motor2pin1 = 4;
int motor2pin2 = 5;
const int trigPin = 7;
const int echoPin = 8;

void setup() {
  Serial.begin(9600);
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

}

float senseDistance(){
  long duration; 
  float distanceCm;

  //send pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  //distance
  duration = pulseIn(echoPin, HIGH);
  distanceCm = (duration * 0.034) / 2;
  Serial.println(distanceCm);

  delay(100);

  return distanceCm;
}

void forward(){
  digitalWrite(motor1pin1, HIGH);
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, HIGH);
  digitalWrite(motor2pin2, LOW);
}

void stop(){
  digitalWrite(motor1pin1, LOW);
  digitalWrite(motor2pin1, LOW);
}

void turnLeft(int time){
  digitalWrite(motor1pin1, HIGH);
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, LOW);
  digitalWrite(motor2pin2, HIGH);
  delay(time);
  digitalWrite(motor1pin1, LOW);
  digitalWrite(motor2pin2, LOW);
}

void loop() {
  float distanceToObject;
  do{
    distanceToObject = senseDistance();
    forward();

  }while(distanceToObject > 20);
  stop();
  delay(1000);
  turnLeft(250);
}
