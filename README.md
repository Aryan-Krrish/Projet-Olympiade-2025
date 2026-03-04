# 🌱 **AquaCompost**
**🏆 Lauréat Olympiades 2025 - Composteur intelligent connecté**

> **🏅 PRIX OLYMPIADES 2025**  
> **Code PARTIEL (50%)** - Pompes de rotation compost → **Contact : [Aryankumar-2007@outlook.com](mailto:Aryankumar-2007@outlook.com)**  
> **NON commercial** - Projet éducatif/non-profit uniquement.

## 🎯 **À quoi ça sert**
**AquaCompost** surveille et régule automatiquement un **composteur aquaponique** :  
- **Température** : 20-25°C (chauffage/ventilation)  
- **Humidité** : 40-50% (pulvérisateur)  
- **Gaz** : MQ2 détecte CO/méthane (ventilation d'urgence)  
- **Interface web** : monitoring smartphone (IP local)

**🏆 Projet primé Olympiades 2025** 

---

## 🛠️ **Matériel requis**
Arduino + WiFiEsp shield (A9,A8)

DHT11 température/humidité (pin 2)

MQ2 gaz (A0)

Fil chauffant (pin 3)

Ventilateur (pin 12)

Pulvérisateur/relais (pin 5)

Alim stable 12V (actionneurs)


---

## 📚 **Bibliothèques Arduino**
WiFiEsp.h (WiFi shield)

dht.h (DHT11)

SoftwareSerial(natif)

---

## 🔌 **Drivers** *(WiFiEsp shield)*
ESP8266 intégré → Drivers CH340 standards Arduino


---

## 🚀 **Installation**
1. **Branche** DHT11, MQ2, actionneurs  
2. **WiFi** : `ssid="Redmi 13C"`, `pass="Sti2d2021/"`  
3. **Upload** → **Notez l'IP dans Serial Monitor**  
4. **Navigateur** : `http://IP_AFFICHÉE` (rafraîchit 20s)

---

## 📱 **Interface Web (smartphone)**
🌡️ Température : 23.4 °C (vert 20-25°C, rouge sinon)
💧 Humidité : 45.2% (vert 40-50%)
☁️ Qualité air : 245 ppm (vert <300, rouge danger)


**Accès** : IP Arduino (visible Serial Monitor)

---

## 🧠 **Logique automatique**
Temp <20°C → 🔴 Chauffage ON
Temp >25°C → 🌀 Ventilation refroidissement
Hum <40% → 💦 Pulvérisateur ON
Hum >50% → 🌀 Ventilation déshumidification
MQ2 >300ppm → 🚨 Ventilation urgence gaz


---

## 📊 **Sortie Serial**
🔴 Chauffage activé !
🌀 Ventilation activée pour refroidissement !
💦 Pulvérisation activée !
🚨 Alerte ! Qualité de l'air dégradée
IP Address: [VOTRE_IP]


---

## ⚙️ **Personnalisation**
```cpp
float tempIdeal = 22.5;     // °C cible
float humIdealMin = 40;     // % min
float humIdealMax = 50;     // % max
int mq2Danger = 300;        // ppm seuil
ssid/pass → Votre WiFi
⚠️ Limitations
Code 50% : pompes rotation compost non incluses (mail requis)

WiFiEsp shield spécifique (pas ESP32 natif)

Pas RTC : pas d'historique données

Réseau local uniquement (pas cloud)

