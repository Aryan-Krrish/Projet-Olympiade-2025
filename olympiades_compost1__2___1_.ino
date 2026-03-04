#include "WiFiEsp.h"
#include "dht.h"
#include <SoftwareSerial.h>

dht DHT;
#define DHT11_PIN 2
SoftwareSerial softserial(A9, A8); // RX, TX

// Définition des broches pour les actionneurs
#define FIL_CHAUFFANT 3
#define VENTILATEUR 12
#define PULVERISATEUR 5

char ssid[] = "Redmi 13C";  // Votre réseau WiFi
char pass[] = "Sti2d2021/";  // Mot de passe du réseau
int status = WL_IDLE_STATUS;
WiFiEspServer server(80);
RingBuffer buf(8);

void setup() {
    Serial.begin(9600);
    softserial.begin(115200);
    softserial.write("AT+CIOBAUD=9600\r\n");
    softserial.write("AT+RST\r\n");
    softserial.begin(9600);
    WiFi.init(&softserial);

    pinMode(FIL_CHAUFFANT, OUTPUT);
    pinMode(VENTILATEUR, OUTPUT);
    pinMode(PULVERISATEUR, OUTPUT);

    if (WiFi.status() == WL_NO_SHIELD) {
        Serial.println("WiFi shield not present");
        while (true);
    }

    while (status != WL_CONNECTED) {
        Serial.print("Attempting to connect to WPA SSID: ");
        Serial.println(ssid);
        status = WiFi.begin(ssid, pass);
    }

    Serial.println("You're connected to the network");
    printWifiStatus();
    server.begin();
}

void loop() {
    int chk = DHT.read11(DHT11_PIN);
    int mq2Value = analogRead(A0);
    float temperature = DHT.temperature;
    float humidity = DHT.humidity;

    regulation(temperature, humidity, mq2Value);

    WiFiEspClient client = server.available();
    if (client) {
        while (client.connected()) {
            if (client.available()) {
                char c = client.read();
                if (c == '\n') {
                    client.print("HTTP/1.1 200 OK\r\n");
                    client.print("Content-Type: text/html; charset=UTF-8\r\n");
                    client.print("Connection: close\r\n");
                    client.print("Refresh: 20\r\n");
                    client.print("\r\n");
                    client.print("<!DOCTYPE HTML>\r\n");
                    client.print("<html><head><meta charset=\"UTF-8\">");
                    client.print("<style>body { text-align: center; font-family: Arial, sans-serif; }");
                    client.print(".green { color: green; }");
                    client.print(".red { color: red; }");
                    client.print("</style></head><body>");

                    client.print("<p class='");
                    if (temperature < 20 || temperature > 25) {
                        client.print("red");
                    } else {
                        client.print("green");
                    }
                    client.print("'>Température : ");
                    client.print(temperature, 1);
                    client.print(" °C</p>");

                    client.print("<p class='");
                    if (humidity < 40 || humidity > 50) {
                        client.print("red");
                    } else {
                        client.print("green");
                    }
                    client.print("'>Humidité : ");
                    client.print(humidity, 1);
                    client.print(" %</p>");

                    client.print("<p class='");
                    if (mq2Value > 300) {
                        client.print("red");
                    } else {
                        client.print("green");
                    }
                    client.print("'>Qualité de l'air (Gaz CO, methane ...) en ppm : ");
                    client.print(mq2Value);
                    client.print("</p>");

                    client.print("</body></html>");
                    break;
                }
            }
        }
        delay(10);
        client.stop();
    }
}

void regulation(float temp, float hum, int mq2) {
    if (temp < 20) {
        digitalWrite(FIL_CHAUFFANT, HIGH);
        digitalWrite(VENTILATEUR, LOW);
        Serial.println("🔴 Chauffage activé !");
    } else if (temp > 25) {
        digitalWrite(FIL_CHAUFFANT, LOW);
        digitalWrite(VENTILATEUR, HIGH);
        Serial.println("🌀 Ventilation activée pour refroidissement !");
    } else {
        digitalWrite(FIL_CHAUFFANT, LOW);
        digitalWrite(VENTILATEUR, LOW);
    }

    if (hum < 40) {
        digitalWrite(PULVERISATEUR, HIGH);
        Serial.println("💦 Pulvérisation activée !");
    } else if (hum > 50) {
        digitalWrite(PULVERISATEUR, LOW);
        digitalWrite(VENTILATEUR, HIGH);
        Serial.println("🌀 Ventilation activée pour réduire l'humidité !");
    } else {
        digitalWrite(PULVERISATEUR, LOW);
    }

    if (mq2 > 300) {
        digitalWrite(VENTILATEUR, HIGH);
        Serial.println("🚨 Alerte ! Qualité de l'air dégradée, ventilation forcée !");
    }
}

void printWifiStatus() {
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());
    IPAddress ip = WiFi.localIP();
    Serial.print("IP Address: ");
    Serial.println(ip);
    Serial.println();
    Serial.print("To see this page in action, open a browser to http://");
    Serial.println(ip);
    Serial.println();
}
