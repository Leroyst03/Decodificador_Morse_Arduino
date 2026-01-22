int buzzer = 9;
int pulsador1 = 10;
int pulsador2 = 11;
int led1 = 12;
int led2 = 13;

#define dw digitalWrite
#define dr digitalRead

String buffer = "";        // Aquí guardamos ".", "-" hasta completar una letra
unsigned long lastPress = 0;
const unsigned long letterGap = 600;  // Pausa para detectar fin de letra

// Tabla Morse básica
char decodeMorse(String code) {
  if (code == ".-") return 'A';
  if (code == "-...") return 'B';
  if (code == "-.-.") return 'C';
  if (code == "-..") return 'D';
  if (code == ".") return 'E';
  if (code == "..-.") return 'F';
  if (code == "--.") return 'G';
  if (code == "....") return 'H';
  if (code == "..") return 'I';
  if (code == ".---") return 'J';
  if (code == "-.-") return 'K';
  if (code == ".-..") return 'L';
  if (code == "--") return 'M';
  if (code == "-.") return 'N';
  if (code == "---") return 'O';
  if (code == ".--.") return 'P';
  if (code == "--.-") return 'Q';
  if (code == ".-.") return 'R';
  if (code == "...") return 'S';
  if (code == "-") return 'T';
  if (code == "..-") return 'U';
  if (code == "...-") return 'V';
  if (code == ".--") return 'W';
  if (code == "-..-") return 'X';
  if (code == "-.--") return 'Y';
  if (code == "--..") return 'Z';

  return '?'; // Si no coincide con nada
}

void setup() {
  pinMode(buzzer, OUTPUT); 
  pinMode(pulsador1, INPUT_PULLUP);
  pinMode(pulsador2, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  Serial.begin(9600);
}

void loop() {

  // BOTÓN DE PUNTO
  if (dr(pulsador1) == LOW) {
    dw(led1, HIGH);
    dw(buzzer, HIGH);
    buffer += ".";          // Guardamos punto
    lastPress = millis();
    delay(150);
  } else {
    dw(led1, LOW);
    dw(buzzer, LOW);
  }

  // BOTÓN DE RAYA
  if (dr(pulsador2) == LOW) {
    dw(led2, HIGH);
    dw(buzzer, HIGH);
    buffer += "-";          // Guardamos raya
    lastPress = millis();
    delay(200);
  } else {
    dw(led2, LOW);
    dw(buzzer, LOW);
  }

  // DETECCIÓN DE FIN DE LETRA
  if (buffer.length() > 0 && millis() - lastPress > letterGap) {
    char letra = decodeMorse(buffer);
    Serial.print("Letra: ");
    Serial.println(letra);
    buffer = "";  // Limpiar para la siguiente letra
  }
}
