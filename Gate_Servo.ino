#include <Servo.h>  // Biblioteca para controlar o servo

Servo myservo;       // Servo da cancela

// Define pinos
int postePin = 11;    // Poste que fica aceso
int sinalPin = 13;    // LED de alerta
int buzzerPin = 7;    // Buzzer de aviso

int posicao = 0;      // Posição inicial da cancela
int passo = 1;        // Passo que o servo vai se mover (1 grau por vez)

void setup() {
  myservo.attach(9);        // Conecta o servo na porta 9
  pinMode(postePin, OUTPUT);
  pinMode(sinalPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(postePin, HIGH);  // Acende o poste
}

void loop() {
  myservo.write(posicao);  // Move a cancela
  posicao += passo;        // Atualiza a posição
  delay(15);               // Define a velocidade
  digitalWrite(sinalPin, HIGH); // Pisca sinal
  delay(50);
  digitalWrite(sinalPin, LOW);

  // Quando a cancela estiver totalmente aberta
  if(posicao >= 90){
    passo = -1;             // Começa a fechar
    for(int i=0; i<3; i++){ // Pisca sinal e toca buzzer 3 vezes
      digitalWrite(sinalPin, HIGH);
      tone(buzzerPin, 440, 200); // Toca nota 440Hz por 200ms
      delay(200);
      digitalWrite(sinalPin, LOW);
      delay(50);
    }
  }

  // Quando a cancela estiver totalmente fechada
  if(posicao <= 0){
    passo = 1;              // Começa a abrir
    for(int i=0; i<10; i++){ // Pisca sinal 10 vezes
      digitalWrite(sinalPin, HIGH);
      delay(100);
      digitalWrite(sinalPin, LOW);
      delay(100);
    }
  }
}
