#include <MFRC522.h>
#include <SPI.h> 
#include <Servo.h>
#include <LiquidCrystal.h>

#define SENSOR_INFRA_RED_PIN 2
#define PIR_SENSOR_IN_PIN    4
#define PIR_SENSOR_OUT_PIN   6
#define SERVO_PIN            9
#define BUZZER_PIN           11
#define RST_PIN              48
// IRQ_PIN                   49
// MISO_PIN                  50
// MOSI_PIN                  51
// SCK_PIN                   52
#define SS_PIN               53
#define TOTAL_VAGAS 1

Servo catraca; // instância o objeto 
int pos = 15;  // posição inicial da catraca

MFRC522 rf_id(SS_PIN, RST_PIN);

const int rs = 35, en = 37, d4 = 39, d5 = 41, d6 = 43, d7 = 45;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

char msg[38] = {
 '*', 'S', 'E', 'N', 'A', 'I', ' ', 'C', 'I', 'M', 'A', 'T', 'E', 'C', '*',
 ' ',
 'B', 'E', 'M', '-', 'V', 'I', 'N', 'D', 'O', 'S', ' ',
 'A', 'O', ' ',
 'B', 'U', 'R', 'A', 'C', 'A', 'O', '!'
};

int vagas_disponiveis = TOTAL_VAGAS;

bool aguardandoCartao = false;
bool vaga_alocada = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(SENSOR_INFRA_RED_PIN, INPUT);
	pinMode(PIR_SENSOR_IN_PIN, INPUT);
  pinMode(PIR_SENSOR_OUT_PIN, INPUT);
  pinMode(BUZZER_PIN, INPUT);

  catraca.attach(SERVO_PIN);
  catraca.write(pos);

  lcd.begin(16,2);
  lcd.clear();

  SPI.begin(); 
  rf_id.PCD_Init();
  rf_id.PCD_DumpVersionToSerial();
}

void loop() {
      
  lcd.setCursor (4,1);
  lcd.print (vagas_disponiveis);
  lcd.setCursor (7,4);
  lcd.print ("VAGAS!");
  lcd.setCursor(0,0);
  for (int i=0; i<38; i++) {
    lcd.print(msg[i]);
  }
  delay (800); // Padrão 500ms, porem lento
  char swaq = msg[0];
  for (int i=0; i<38; i++) {
    msg[i]=msg[i+1];
  }
  msg[37]=swaq;

  if (digitalRead(SENSOR_INFRA_RED_PIN) == LOW && !aguardandoCartao) {
    aguardandoCartao = true;

    Serial.println("Carro Detectado"); 
    lcd.clear();
    lcd.setCursor(5,0);
    lcd.print("Carro");
    lcd.setCursor(3,1);
    lcd.print("Detectado!");

    delay(1000);

    lcd.clear();
    lcd.setCursor(2,0);
    lcd.print("Aproxime seu");
    lcd.setCursor(5,1);
    lcd.print("cartao!");
  
    if (vagas_disponiveis > 0) {
      int pass = rfunc(); // Chamando função de SCAN do cartao RFID
      if(pass == 1) {
        lcd.clear();
        lcd.print ("Abrindo Catraca!");
        lcd.setCursor(0,1);
        lcd.print ("SERGIO EU TE AMO");
        Serial.println("Abrindo Catraca!");

        for (pos = 15; pos <= 115; pos += 1) {
          catraca.write(pos);
          delay(15);

          lcd.noDisplay();
          delay(15);

          lcd.display();
          delay(15);
        }
      
        vagas_disponiveis--;
        lcd.clear();
        lcd.setCursor(5,0);
        lcd.print("Catraca");
        lcd.setCursor(4,1);
        lcd.print("Aberta!");
        Serial.println("Catraca Aberta!");

        // Wait for the car to pass through IR2
        while (digitalRead(PIR_SENSOR_IN_PIN) == HIGH) {
          delay(100);
        }

        // Wait for the car to completely leave IR2
        while (digitalRead(PIR_SENSOR_IN_PIN) == LOW) {
          delay(100);
        }

        delay(3000); // Wait 3 seconds before closing the gate

        lcd.clear();
        lcd.setCursor(4,0);
        lcd.print("Fechando");
        lcd.setCursor(4,1);
        lcd.print("Catraca!");
        for (pos = 115; pos >= 15; pos -= 1) {
          catraca.write(pos);
          delay(15);

          lcd.noDisplay();
          delay(15);

          lcd.display();
          delay(15);
        }

        Serial.println("Catraca Fechada!");
      }

    } else {
      Serial.println("Sem vagas!");
      lcd.clear();
      lcd.setCursor(3,0);
      lcd.print("SEM VAGAS!");
      lcd.setCursor(3,1);
      lcd.print("SEM VAGAS!");
      
      for (int i=0; i<=90; i++) {
          lcd.noDisplay();
          delay(15);
          
          lcd.display();
          delay(15);
      }
    }
    aguardandoCartao = false;
  }

  if (digitalRead(PIR_SENSOR_OUT_PIN) == HIGH && !vaga_alocada) {
      vaga_alocada = true;
      vagas_disponiveis++;
  }
  if (digitalRead(PIR_SENSOR_OUT_PIN) == LOW) {
      vaga_alocada = false;
  }

  lcd.clear();
}

int rfunc() {
  Serial.println("Insira o cartão:");
  delay(100);

  while (true) {
    if (rf_id.PICC_IsNewCardPresent() && rf_id.PICC_ReadCardSerial()) {
      break;
    }
    delay(300);
  }

  lcd.clear();
  lcd.setCursor(3,0);
  lcd.print("ESCANEANDO");
  Serial.println("Escaneando");

  String id_acess = "";
  for (byte i = 0; i < rf_id.uid.size; i++) {
    tone(BUZZER_PIN, 440);
    id_acess.concat(String(rf_id.uid.uidByte[i] < 0x10 ? " 0" : " "));
    id_acess.concat(String(rf_id.uid.uidByte[i], HEX));
    delay(300);
    noTone(BUZZER_PIN);
  }

  id_acess.toUpperCase();
    if (id_acess.substring(1) == "3B 17 C7 0C" || id_acess.substring(1) == "69 19 CC 7E") {
    Serial.println("Liberado.");
    delay(1500);
    return 1;
  } else {
    Serial.println("Cartão errado.");
    delay(1500);
    return 0;
  }
}