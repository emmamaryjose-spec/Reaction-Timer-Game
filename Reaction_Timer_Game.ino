const int LED_PIN = 8;
const int BUTTON_PIN = 2;

unsigned long waitingtime = 0;
unsigned long ledtime = 0;
unsigned long starttime = 0;
unsigned long reactiontime = 0;

int state = 2;
unsigned long endtime = 0;

unsigned long besttime = 0;
bool best = false;

void startGame()
{
  digitalWrite(LED_PIN,LOW);
  waitingtime = random(3000,7001);
  Serial.println();
  Serial.println("------------------------");
  Serial.println("wait for the led");
  starttime = millis();
  state = 0;
}

void setup()
{
  pinMode(LED_PIN,OUTPUT);
  pinMode(BUTTON_PIN,INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(9600);
  randomSeed(analogRead(A0));
}

void loop()
{
  unsigned long currenttime = millis();
  switch(state)
  {
    case 0:
    {
      if(digitalRead(BUTTON_PIN) == LOW)
      {
          Serial.println("Too early");
          state = 2;
      }
      else if(currenttime - starttime >= waitingtime)
      {
        digitalWrite(LED_PIN,HIGH);
        ledtime = millis();
        state = 1;
      }
      break;
    }

    case 1:
    {
      if (digitalRead(BUTTON_PIN)==LOW)
      {
        reactiontime = millis() - ledtime;
        digitalWrite(LED_PIN, LOW);

        Serial.print("Reaction time : ");
        Serial.print(reactiontime);
        Serial.println(" ms");

        if(reactiontime < 250)
          Serial.println("Excellent");
        else if(reactiontime <= 500)
          Serial.println("Good");
        else
          Serial.println("Try Again");

        if (!best || reactiontime < besttime)
        {
          besttime = reactiontime;
          best = true;
          Serial.println("New Best Score");
        }

        Serial.print("Best score : ");
        Serial.print(besttime);
        Serial.println(" ms");
        state = 2;
      }
      break;
    }

    case 2:
      if(digitalRead(BUTTON_PIN)==HIGH)
      {
        endtime = millis();
        state=3;
      }
      break;

    case 3:
    {
      if (digitalRead(BUTTON_PIN) == LOW)
      {
        state = 2;
      }
      else if(currenttime - endtime >= 2000)
      {
        startGame();
      }
      break;
    }
  }

}