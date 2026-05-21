int sensorPin = 2;
int buzzerPin = 8;
int ledPin = 13;

unsigned long closedEyeTime = 0;
bool sleeping = false;

void setup()
{
    pinMode(sensorPin, INPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(ledPin, OUTPUT);

    Serial.begin(9600);
}

void loop()
{
    int sensorValue = digitalRead(sensorPin);

    // Eye Closed
    if(sensorValue == LOW)
    {
        if(closedEyeTime == 0)
        {
            closedEyeTime = millis();
        }

        // If eyes closed for more than 3 seconds
        if(millis() - closedEyeTime > 3000)
        {
            digitalWrite(buzzerPin, HIGH);
            digitalWrite(ledPin, HIGH);

            Serial.println("Sleep Detected!");
            sleeping = true;
        }
    }
    else
    {
        closedEyeTime = 0;
        sleeping = false;

        digitalWrite(buzzerPin, LOW);
        digitalWrite(ledPin, LOW);

        Serial.println("Driver Awake");
    }
}