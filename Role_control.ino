#define BLYNK_TEMPLATE_ID "TMPL664MUlt0_"
#define BLYNK_TEMPLATE_NAME "controll1111"
#define BLYNK_AUTH_TOKEN "sNkUlWW7HAeb1xLsdDOGbjLGSonA85vA"

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// AUTH TOKEN (Sabit tanım üzerinden alınır)
char auth[] = BLYNK_AUTH_TOKEN; 

// WiFi Bilgileriniz
char ssid[] = "FiberHGW_VE58FF_2.4GHz";      // WiFi ağınızın adı (SSID)
char pass[] = "mpULcR9r3tAD";         // WiFi ağınızın şifresi


//char ssid[] = "Redmi Note 12 Pro 5G";      // WiFi ağınızın adı (SSID)
//char pass[] = "0987654321";         // WiFi ağınızın şifresi

// Rölenin bağlı olduğu ESP8266 pini (D1 pini GPIO 5'tir.)
const int ROLE_PIN = 5; // NodeMCU kullanıyorsanız D1 için bu numara kullanılmalı.

// =========================================================================
// SETUP FONKSİYONU
// =========================================================================

void setup()
{
  Serial.begin(115200);
  
  // 1. Röle pinini çıkış olarak ayarla (KRİTİK)
  pinMode(ROLE_PIN, OUTPUT);
  
  // 2. Başlangıçta röleyi bırak (KAPALI konuma getir).
  // Active Low için HIGH sinyali KAPALI demektir.
  digitalWrite(ROLE_PIN, HIGH); 
  
  // 3. Blynk bağlantısını başlat
  Blynk.begin(auth, ssid, pass);
}

// =========================================================================
// LOOP FONKSİYONU
// =========================================================================

void loop()
{
  Blynk.run();
}

// =========================================================================
// BLYNK KONTROL FONKSİYONU
// =========================================================================

// Blynk uygulamasındaki butonu V1 SANAL PİNİNE ayarlayın!
BLYNK_WRITE(V1)
{
  int pinValue = param.asInt(); // Butondan gelen değer (0 veya 1)

  // Gelen değer 1 (AÇIK) ise röleyi çek, 0 (KAPALI) ise bırak
  if (pinValue == 1) {
    // Active Low (Aktif Düşük) için LOW sinyali AÇIK komutudur
    digitalWrite(ROLE_PIN, LOW); 
    Serial.println("Röle AÇIK");
  } else {
    // Active Low (Aktif Düşük) için HIGH sinyali KAPALI komutudur
    digitalWrite(ROLE_PIN, HIGH); 
    Serial.println("Röle KAPALI");
  }
}