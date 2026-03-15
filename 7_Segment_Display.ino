const int segmentPins[7] = {D2, D3, D4, D5, D6, D7, D8};
const bool digits[10][7] = {
  {1,1,1,1,1,1,0},
  {0,1,1,0,0,0,0},
  {1,1,0,1,1,0,1},
  {1,1,1,1,0,0,1},
  {0,1,1,0,0,1,1},
  {1,0,1,1,0,1,1},
  {1,0,1,1,1,1,1},
  {1,1,1,0,0,0,0},
  {1,1,1,1,1,1,1},
  {1,1,1,1,0,1,1},
};

void setup(){
  for(int i=0; i<7; i++){
    pinMode(segmentPins[i],OUTPUT);
  }
}

void displayDigit(int num){
  for (int i=0; i<7; i++){
    digitalWrite(segmentPins[i], digits[num][i]? HIGH:LOW);
  }
}

void loop(){
  for(int digit=0; digit<=9; digit++){
    displayDigit(digit);
    delay(1000);
  }
}