// Dual magnetic pendulum driver software.  Version 1.2, 11-20-2026 Kevin Loughin

//  V1.1 11-21-2026 Added a no-pulse manual mode when the pot is all the way to minimum.
//  Random interval still on maximum on the pot.

//  V1.2 11-22-2026 Added programmable sequences.  The random routine will sometimes run
//  a sequence and then return to randomness for awhile.

//  V1.3 11-24-2026 Retuned for new 1mm longer pendulums with two mags per.


// Declare variables.

const int pulsePeriodMsdefault = 345;// Default value, should match the swing period in millisecs
const int pulseDurationMs = 9;    // How long the output stays HIGH, pulse width.
int lowrange = 340; // Low end of the adjustable period.
int highrange = 376; // Hige end of the adjustable period.

const int outputPin = 2;   // The pin we will pulse HIGH, drives the coil circuit
const int LEDpin = 13;
const int inputPin = A0; // A pot connected between 5v and gnd. Tuning adjustment.
float lastvalue = 0; //tracks value to avoid unneeded work.
float pulsePeriodMs = pulsePeriodMsdefault; // Working variable during run.
const unsigned long interval = 30000UL; // in random mode, change every 30 seconds
unsigned long lastRndTime = millis();// The last timestamp a random period was generated.
int randomperiod = 345; // The variable that will hold our current random period.
int pulseflag = 0; // tracks the state  of the output pin
float pulse = 0; // When set to the pulse duration, the IRQ routine fires the pin for X Ms.
int rawpot = 0; // variable for the current potentiometer value.
int lastpot = 0; // Used for smoothing input.

// Data structure for demo mode is below.
// The sequence is a series of period values and number of milliseconds
// to delay before the next step. This default sequence will slowly ramp
// up the clapping action to almost maximum before dropping back to a random
// period. Leading to a bit of a dance, maybe settling back into a new pattern.

  struct Step {
  int first;
  int second;
};

Step seq1[] = {
  {344, 4500},
  {350, 20000},
  {353, 15000},
  {358, 4500},
  {361, 15000},
  {365, 4500},
  {369, 15000},
  {370, 10000},
  {371, 7000},
  {372, 4500},
  {373, 4000},
  {360, 3000},
  {374, 30000}
};

Step* currentSeq = seq1;
int currentLen = sizeof(seq1) / sizeof(seq1[0]);


// Set things up.

void setup() {

  Serial.begin(9600); //Used for status output.
  randomSeed(analogRead(A2)); // Seed the random number gen with noise.
  pinMode(outputPin, OUTPUT); // Set the pulse pin to output mode
  pinMode(LEDpin, OUTPUT);
  pinMode(inputPin, INPUT); // Set the analog pin to input.
  
  digitalWrite(outputPin, LOW); // Ensure output starts LOW
  digitalWrite(LEDpin, LOW);

  Serial.println();
  Serial.println("---------------------------");
  Serial.println("((Resonance))  Kinetic Art.");
  Serial.println("By Kevin Loughin. Nov. 2026");
  Serial.println("---------------------------");
  Serial.println("Starting up and stabilizing");

// Setup the timer for the interrupt routine

  OCR0A = 0xAF;
  TIMSK0 |= _BV(OCIE0A);
}


// interrupt handler routine.  Handles the pulse pin, runs 1000 times per second

SIGNAL(TIMER0_COMPA_vect)
{
  if (pulse) // If we're in the pulse period, count down and make sure output is high
  {
    if (!pulseflag) // I use a flag so I only have to do this change if needed.
    {
      //digitalWrite(LEDpin, HIGH); // Enable to strobe an LED.
      digitalWrite(outputPin, HIGH);
      pulseflag = 1; // Set the flag so we only do this once.
    }
    pulse--; // Decrement the pulse period. It's a counter.
  }
  if (!pulse) // if we're not in the pulse period, make sure the output is low.
  {
    if (pulseflag) // Again using the flag so we don't waste time on uneeded I/O.
    {
      digitalWrite(outputPin, LOW);
      //digitalWrite(LEDpin, LOW); // Strobe off.
      pulseflag--; // reset the flag so we only do this once.
    }
  }
}



// Here we go, main loop below.

void loop() 
{
  
  rawpot = analogRead(inputPin); // First, we read the pot.
  
  if(abs(rawpot - lastpot) < 5) // filter out drift.
    {
      rawpot = lastpot; // If the change was less than 5, keep old value.
    }
  lastpot=rawpot; // Remember the current value.
  
  if(rawpot > 10 and rawpot <= 1013)  // If we're in the tuning range, set the period.
    {
      float pulsePeriod = lowrange + (rawpot / 1023.0) * (highrange - lowrange);
      
      if(pulsePeriod != lastvalue) // Check if we've already set this value.
      {
        pulsePeriodMs = pulsePeriod; // Set the new value.
        lastvalue = pulsePeriod; // remember that we've set it.
        Serial.print("User value:"); // Status update.
        Serial.println(pulsePeriodMs);
      }
    }

  if (rawpot <= 10)  // If we're at minimum on pot, randomize once per interval.
    {
      unsigned long currentTime = millis(); // Get the current time.

      if (currentTime - lastRndTime >= interval) // Check if our random interval has passed.
      {
        lastRndTime = currentTime; // reset timer for the next interval

        int randomperiod = random(lowrange, highrange); // Pick a random period in range.
        pulsePeriodMs = randomperiod; // Set the new value.
        Serial.print("Random period:"); // Status update.
        Serial.println(pulsePeriodMs);
        
      // Run the demo once in awhile. Roll the dice!
      if (random(1, 6) == 4) // Pick a random number go if it's a match
        {
          demo(); // Call the sequence player function.
        }

      }
   }

   delay(pulsePeriodMs); // Wait the set number of milliseconds before pulsing

   if (rawpot <= 1013)   // if we're below maximum on the pot, pulse, otherwise manual mode.
   {
    pulse = pulseDurationMs; // Set the pulse variable, IRQ routine handles the pulse.
   }
// End of main loop.
}

// Sequence player function. Reads a series of changes from data structure and runs
// through them.  Allows repeatable demos.

void demo() {
  Serial.println("__________________________");
  Serial.println("Running demo seq1");
  Serial.println("Pausing 10 secs to settle");
  delay(10000); // pause everything for 10secs for it to settle

// Switch to seq1 and compute its length automatically
// Eventually impliment randomized multiple sequences.
    currentSeq = seq1;
  currentLen = sizeof(seq1) / sizeof(seq1[0]); // Get the number of events.

// Read through steps of sequence and run each.
  int i = 0; // Counter.
  while (i < currentLen) { // Sequence loop.
    int a = currentSeq[i].first; // Read value one of entry i
    unsigned long durationMs = (unsigned long)currentSeq[i].second; // Read value 2

// Status update.
    Serial.print("Running, Period:");
    Serial.print(a);
    Serial.print(" duration:");
    Serial.println(durationMs);

// Run the next step.
    unsigned long stepStart = millis(); // Grab current time.
    while (millis() - stepStart < durationMs) { // Check if we've run long enough yet.
      delay(a); // Wait for our current period.
      pulse = pulseDurationMs; // Set the variable so the IRQ routine fires a pulse.
    }

    i++; // Increment counter for this sequence.
  }
// End of function.
}
