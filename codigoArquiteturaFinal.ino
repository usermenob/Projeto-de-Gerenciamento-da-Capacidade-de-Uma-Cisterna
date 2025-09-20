#define trigger 6
#define echo 7
#define ledVermelho 10
#define ledVerde 12
#define PinoSom 5

float distancia;
float duracao;
// Velocidade do som (em cm/microsegundo) e dividida por 2
const float velocidade = 0.034 / 2;

void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(ledVermelho, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(PinoSom, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Emite pulso no trigger
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);  //para estabilizar
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10); // Pulso de 10 microssegundos
  digitalWrite(trigger, LOW);

  // Mede a duração do pulso de retorno no echo
  duracao = pulseIn(echo, HIGH, 30000); // Timeout de 30ms (30000 microssegundos)

  if (duracao == 0) {
    Serial.println("Nenhum objeto detectado. Verifique o sensor ou a distância.");
    digitalWrite(ledVermelho, LOW); // Os dois ficam apagados
    digitalWrite(ledVerde, LOW);
    return; // para o loop
  }

  distancia = duracao * velocidade;

  Serial.print("Distância: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // LEDs
  if (distancia > 6) {
    digitalWrite(ledVermelho, LOW); 
    digitalWrite(ledVerde, HIGH); // Acende o LED VERDE quando ta DISTANTE
  } else if (distancia <= 6) {
    digitalWrite(ledVermelho, HIGH); // Acende o LED VERMELHO quando ta PROXIMO
    digitalWrite(ledVerde, LOW); 
  }

  // Buzzer
  if (distancia < 4) {
    tone(PinoSom, 1000);
    delay(1000);
    noTone(PinoSom);
  } else {
    noTone(PinoSom); // som está desligado para outras distâncias
  }

  delay(100); // pausa para estabilizar as leituras
}
