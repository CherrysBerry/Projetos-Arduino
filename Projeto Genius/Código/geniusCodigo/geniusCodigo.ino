const int ledVerde = 13;
const int ledAma = 12;
const int ledVerm = 11;
const int ledAzul = 10;
const int botaoVerde = 9;
const int botaoAma = 8;
const int botaoVerm = 7;
const int botaoAzul = 6;
const int botaoStart = 5;
const int botaoOff = 4;

int corAtual;
int sequencia[100];
int rodada = 1;

void setup() {
  Serial.begin(9600);
  
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAma, OUTPUT);
  pinMode(ledVerm, OUTPUT);
  pinMode(ledAzul, OUTPUT);

  pinMode(botaoVerde, INPUT);
  pinMode(botaoAma, INPUT);
  pinMode(botaoVerm, INPUT);
  pinMode(botaoAzul, INPUT);
  pinMode(botaoStart, INPUT);
  pinMode(botaoOff, INPUT);
  
  randomSeed(analogRead(A0));
}

void loop() {
  if (digitalRead(botaoStart) == HIGH) {
    IniciarJogo();
    delay(500);
    while (rodada > 0) {
      IniciarJogo();
      if (digitalRead(botaoOff) == HIGH) {
        break;
      }
      delay(800);
    }
  }
  else{
    randomSeed(millis());
  }

  if (digitalRead(botaoOff) == HIGH) {
    digitalWrite(ledVerde, HIGH); 
    digitalWrite(ledAma, HIGH);
    digitalWrite(ledVerm, HIGH);  
    digitalWrite(ledAzul, HIGH);
    delay(500);
    digitalWrite(ledVerde, LOW);  
    digitalWrite(ledAma, LOW);
    digitalWrite(ledVerm, LOW);   
    digitalWrite(ledAzul, LOW);
    ResetarJogo();
    return;
  }
}

void IniciarJogo() {
  if (rodada <= 100) {
    sequencia[rodada - 1] = random(1, 5);
  }
  delay(500);
  for (int i = 0; i < rodada; i++) {
    corAtual = sequencia[i];
    switch (corAtual) {
      case 1: digitalWrite(ledVerde, HIGH); 
        delay(300); 
        digitalWrite(ledVerde, LOW); 
        break;
      case 2: 
        digitalWrite(ledAma, HIGH);   
        delay(300); 
        digitalWrite(ledAma, LOW);   
        break;
      case 3: 
        digitalWrite(ledVerm, HIGH);  
        delay(300); 
        digitalWrite(ledVerm, LOW);  
        break;
      case 4: 
        digitalWrite(ledAzul, HIGH);  
        delay(300); 
        digitalWrite(ledAzul, LOW);  
      break;
    }
    delay(200);
  }
  for (int i = 0; i < rodada; i++) {
    int botaoPressionado = 0;
    while (botaoPressionado == 0) {
      if (digitalRead(botaoOff) == HIGH) {
        ResetarJogo();
        digitalWrite(ledVerde, HIGH); digitalWrite(ledAma, HIGH);
        digitalWrite(ledVerm, HIGH);  digitalWrite(ledAzul, HIGH);
        delay(300);
        digitalWrite(ledVerde, LOW);  digitalWrite(ledAma, LOW);
        digitalWrite(ledVerm, LOW);   digitalWrite(ledAzul, LOW);
        return;
      }
      if (digitalRead(botaoVerde) == HIGH) 
        botaoPressionado = 1;
      if (digitalRead(botaoAma) == HIGH)   
        botaoPressionado = 2;
      if (digitalRead(botaoVerm) == HIGH)  
        botaoPressionado = 3;
      if (digitalRead(botaoAzul) == HIGH)  
        botaoPressionado = 4;
    }
    if (botaoPressionado == 1){ 
      digitalWrite(ledVerde, HIGH); 
      delay(200); 
      digitalWrite(ledVerde, LOW);
    }
    if (botaoPressionado == 2){ 
      digitalWrite(ledAma, HIGH);   
      delay(200); 
      digitalWrite(ledAma, LOW); 
    }
    if (botaoPressionado == 3){ 
      digitalWrite(ledVerm, HIGH);  
      delay(200); 
      digitalWrite(ledVerm, LOW); 
    }
    if (botaoPressionado == 4){ 
      digitalWrite(ledAzul, HIGH);  
      delay(200); 
      digitalWrite(ledAzul, LOW); 
    }
    while (
      digitalRead(botaoVerde) == HIGH || digitalRead(botaoAma) == HIGH || digitalRead(botaoVerm) == HIGH || digitalRead(botaoAzul) == HIGH
    ){
      delay(10);
    }
    if (botaoPressionado != sequencia[i]) {
      digitalWrite(ledVerde, HIGH); 
      digitalWrite(ledAma, HIGH);
      digitalWrite(ledVerm, HIGH);  
      digitalWrite(ledAzul, HIGH);
      delay(500);
      digitalWrite(ledVerde, LOW);  
      digitalWrite(ledAma, LOW);
      digitalWrite(ledVerm, LOW);   
      digitalWrite(ledAzul, LOW);
      ResetarJogo();
      return; 
    }
  }
  rodada++;
}

void ResetarJogo() {
  rodada = 1;
  for (int i = 0; i < 100; i++) {
    sequencia[i] = 0;
  }
}