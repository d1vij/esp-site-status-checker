#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>

#define SSID "WIFI_SSID"
#define PASSWORD "WIFI_PASSWORD"

constexpr const int RESPONSE_TIMEOUT = 10000;  // 10s
constexpr const int CHECK_INTERVAL = 30000;      // 30s
String URL{"http://192.168.1.20:32023/"};

void wifi_event_handler_cb(WiFiEvent_t event, WiFiEventInfo_t info);
void print_wifi_info();
void connect_to_wifi();

unsigned long lasttime = 0;

int pings = 0;
void setup() {
    Serial.begin(115200);
    Serial.println("\nBoard Started");

    WiFi.mode(WIFI_STA);
    WiFi.onEvent(wifi_event_handler_cb);
    connect_to_wifi();
}

void loop() {
    unsigned long now = millis();

    if ((now - lasttime) >= CHECK_INTERVAL) {
        lasttime = now;

        pings++;
        Serial.printf("[*] Ping %d\n", pings);

        HTTPClient http;
        http.setTimeout(RESPONSE_TIMEOUT);
        http.begin(URL);
        int statusCode = http.GET();

        if (statusCode > 0) {
            Serial.println("[*] Server ping successfull");

            if (statusCode != 200)
                Serial.printf("Status code - %d\n", statusCode);
            
                
        } else {
            Serial.println("[-] Error in connecting to server");
            Serial.printf("Status Code - %d\n", statusCode);
        }

        http.end();
    }
};

void connect_to_wifi(){
    WiFi.begin(SSID, PASSWORD);
    Serial.print("Connecting");

    while(WiFi.status() != WL_CONNECTED){
        Serial.print(".");
        delay(200);
    }
    Serial.print('\n');
}

void print_wifi_info() {
    Serial.print("Local IP addr ");
    Serial.println(WiFi.localIP());

    Serial.print("Network RSSI ");
    Serial.printf("%d dBm\n", WiFi.RSSI());
}

void wifi_event_handler_cb(WiFiEvent_t event_code, WiFiEventInfo_t info) {
    switch (event_code) {
        case ARDUINO_EVENT_WIFI_READY:
            Serial.println("[*] Board ready to connect");
            break;
        case ARDUINO_EVENT_WIFI_STA_CONNECTED:
            Serial.println("[*] Board connected to wifi");
            break;
        case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
            Serial.println("[*] Board disconnected from wifi");
            delay(1000);
            connect_to_wifi();
            break;
        case ARDUINO_EVENT_WIFI_STA_GOT_IP:
            Serial.println("[*] Got IP");
            print_wifi_info();
            break;
        default:
            Serial.println("[*] Unknown event with code " + String(event_code));
            break;
    }

    return;
}
