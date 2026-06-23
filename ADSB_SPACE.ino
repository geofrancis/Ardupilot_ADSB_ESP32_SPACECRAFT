
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <HardwareSerial.h>
#include "mavlink/common/mavlink.h"

// =====================================================
// 1. HARDWARE & COMMUNICATION CONFIGURATION
// =====================================================
const int MONITOR_BAUD_RATE      = 115200;
const int MAVLINK_BAUD_RATE     = 57600;  
const int PIN_MAVLINK_TX        = 17;     
const int PIN_MAVLINK_RX        = 16;     

// =====================================================
// 2. NETWORK & API CONFIGURATION
// =====================================================
const char* NETWORK_SSID           = "2.4";
const char* NETWORK_PASSWORD       = "password";
const String RADAR_API_KEY            = "**********";
// =====================================================
// 3. RADAR & TIMING PARAMETERS
// =====================================================
const int HORIZON_CONE_DEG      = 15;     
const int FILTER_CATEGORY_ALL   = 0;      
const unsigned long API_REFRESH_INTERVAL_MS = 60000; 
const unsigned long MAVLINK_STREAM_RATE_MS  = 1000;  
const int MAVLINK_PACING_DELAY_MS           = 5;     // 5ms gap between packets to prevent lockups
const int BOOT_UP_COOLDOWN_MS               = 1000;

// =====================================================
// 4. DATA CONVERSION CONSTANTS
// =====================================================
const int MAX_TRACKED_SATELLITES = 25;
const float MAVLINK_E7_TO_DEG    = 10000000.0;
const float MM_TO_METERS         = 1000.0;
const float KM_TO_MILLIMETERS    = 1000000.0;
const float DEG_TO_MAVLINK_E7    = 10000000.0;
const uint8_t ADSB_EMITTER_SPACE = 14;  
const uint16_t ADS_B_VALID_FLAGS = 0x1F; 
const uint16_t SQUAWK_CODE_SPACE = 7777; 
const uint16_t SATELLITE_SPEED_CMS = 700000; 

const uint8_t SYSTEM_ID_GROUND_STATION = 255; 
const uint8_t COMPONENT_ID_ADS_B_SYSTEM = MAV_COMP_ID_ADSB;

// =====================================================
// STRUCTS & GLOBAL STATE
// =====================================================
struct SpaceTarget {
  uint32_t catalogId;
  char identifier[9];
  int32_t latE7;
  int32_t lonE7;
  int32_t altMm;
};

SpaceTarget activeRadarInventory[MAX_TRACKED_SATELLITES];
int trackedSatelliteCount             = 0;
unsigned long lastApiFetchTimestamp   = 0;
unsigned long lastMavlinkTransmission = 0;

float currentLat = 0.0;
float currentLon = 0.0;
float currentAlt = 0.0;
bool isGpsFixAcquired = false;

HardwareSerial ArduPilotSerial(2); 

void setup() {
  Serial.begin(MONITOR_BAUD_RATE);
  ArduPilotSerial.begin(MAVLINK_BAUD_RATE, SERIAL_8N1, PIN_MAVLINK_RX, PIN_MAVLINK_TX);
  delay(BOOT_UP_COOLDOWN_MS);
  
  Serial.println("\n--- MAVLINK GPS TELEMETRY RECEIVER ---");
  WiFi.begin(NETWORK_SSID, NETWORK_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Network connected.");
  Serial.println("Awaiting GPS synchronization from flight controller...");
}

void loop() {
  unsigned long currentRuntimeMs = millis();

  readMavlinkTelemetry();

  if (isGpsFixAcquired && (currentRuntimeMs - lastApiFetchTimestamp >= API_REFRESH_INTERVAL_MS || lastApiFetchTimestamp == 0)) {
    lastApiFetchTimestamp = currentRuntimeMs;
    executeSpaceRadarScan();
  }

  if (currentRuntimeMs - lastMavlinkTransmission >= MAVLINK_STREAM_RATE_MS) {
    lastMavlinkTransmission = currentRuntimeMs;
    emitMavlinkTelemetry();
  }
}

void readMavlinkTelemetry() {
  mavlink_message_t incomingMessage;
  mavlink_status_t parsingStatus;

  while (ArduPilotSerial.available() > 0) {
    uint8_t standardByte = ArduPilotSerial.read();
    
    if (mavlink_parse_char(MAVLINK_COMM_0, standardByte, &incomingMessage, &parsingStatus)) {
      if (incomingMessage.msgid == MAVLINK_MSG_ID_GLOBAL_POSITION_INT) {
        mavlink_global_position_int_t currentPosition;
        mavlink_msg_global_position_int_decode(&incomingMessage, &currentPosition);

        currentLat = (float)currentPosition.lat / MAVLINK_E7_TO_DEG;
        currentLon = (float)currentPosition.lon / MAVLINK_E7_TO_DEG;
        currentAlt = (float)currentPosition.alt / MM_TO_METERS; 

        if (currentPosition.lat != 0 && currentPosition.lon != 0) {
          if (!isGpsFixAcquired) {
            Serial.println("\n[!] GPS Position Locked From ArduPilot!");
          }
          isGpsFixAcquired = true;
        }
      }
    }
  }
}

void executeSpaceRadarScan() {
  Serial.printf("[RADAR] Scanning sky using active location: %.4f, %.4f\n", currentLat, currentLon);
  
  String queryURL = "https://api.n2yo.com/rest/v1/satellite/above/" + 
                    String(currentLat, 4) + "/" + 
                    String(currentLon, 4) + "/" + 
                    String(currentAlt, 1) + "/" + 
                    String(HORIZON_CONE_DEG) + "/" + 
                    String(FILTER_CATEGORY_ALL) + "/&apiKey=" + RADAR_API_KEY;

  HTTPClient client;
  client.begin(queryURL);    geofrancis
    Ardupilot_ADSB_ESP32_SPACECRAFT

Repository navigation

    Code
    Issues
    Pull requests
    Agents
    Actions
    Projects
    Wiki
    Security and quality
    Insights
    Settings

Parent directory contains leading or trailing whitespace.

    Ardupilot_ADSB_ESP32_SPACECRAFT/ #include <WiFi.h> #include <HTTPClient.h> #include <ArduinoJson.h> #include <HardwareSerial.h> #include "mavlink/common/mavlink.h" // ===================================================== // 1. HARDWARE & COMMUNICATION CONFIGURATION // ===================================================== const int MONITOR_BAUD_RATE = 115200; const int MAVLINK_BAUD_RATE = 57600; const int PIN_MAVLINK_TX = 17; const int PIN_MAVLINK_RX = 16; // ===================================================== // 2. NETWORK & API CONFIGURATION // ===================================================== const char* NETWORK_SSID = "2.4GN"; const char* NETWORK_PASSWORD = "passw0rded"; const String RADAR_API_KEY = "LDP5GC-DDVZCT-9HMTDJ-5CGP"; // ===================================================== // 3. RADAR & TIMING PARAMETERS // ===================================================== const int HORIZON_CONE_DEG = 15; const int FILTER_CATEGORY_ALL = 0; const unsigned long API_REFRESH_INTERVAL_MS = 60000; const unsigned long MAVLINK_STREAM_RATE_MS = 1000; const int MAVLINK_PACING_DELAY_MS = 5; // 5ms gap between packets to prevent lockups const int BOOT_UP_COOLDOWN_MS = 1000; // ===================================================== // 4. DATA CONVERSION CONSTANTS // ===================================================== const int MAX_TRACKED_SATELLITES = 25; const float MAVLINK_E7_TO_DEG = 10000000.0; const float MM_TO_METERS = 1000.0; const float KM_TO_MILLIMETERS = 1000000.0; const float DEG_TO_MAVLINK_E7 = 10000000.0; const uint8_t ADSB_EMITTER_SPACE = 14; const uint16_t ADS_B_VALID_FLAGS = 0x1F; const uint16_t SQUAWK_CODE_SPACE = 7777; const uint16_t SATELLITE_SPEED_CMS = 700000; const uint8_t SYSTEM_ID_GROUND_STATION = 255; const uint8_t COMPONENT_ID_ADS_B_SYSTEM = MAV_COMP_ID_ADSB; // ===================================================== // STRUCTS & GLOBAL STATE // ===================================================== struct SpaceTarget { uint32_t catalogId; char identifier[9]; int32_t latE7; int32_t lonE7; int32_t altMm; }; SpaceTarget activeRadarInventory[MAX_TRACKED_SATELLITES]; int trackedSatelliteCount = 0; unsigned long lastApiFetchTimestamp = 0; unsigned long lastMavlinkTransmission = 0; float currentLat = 0.0; float currentLon = 0.0; float currentAlt = 0.0; bool isGpsFixAcquired = false; HardwareSerial ArduPilotSerial(2); void setup() { Serial.begin(MONITOR_BAUD_RATE); ArduPilotSerial.begin(MAVLINK_BAUD_RATE, SERIAL_8N1, PIN_MAVLINK_RX, PIN_MAVLINK_TX); delay(BOOT_UP_COOLDOWN_MS); Serial.println("\n--- MAVLINK GPS TELEMETRY RECEIVER ---"); WiFi.begin(NETWORK_SSID, NETWORK_PASSWORD); while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); } Serial.println("\nWiFi Network connected."); Serial.println("Awaiting GPS synchronization from flight controller..."); } void loop() { unsigned long currentRuntimeMs = millis(); readMavlinkTelemetry(); if (isGpsFixAcquired && (currentRuntimeMs - lastApiFetchTimestamp >= API_REFRESH_INTERVAL_MS || lastApiFetchTimestamp == 0)) { lastApiFetchTimestamp = currentRuntimeMs; executeSpaceRadarScan(); } if (currentRuntimeMs - lastMavlinkTransmission >= MAVLINK_STREAM_RATE_MS) { lastMavlinkTransmission = currentRuntimeMs; emitMavlinkTelemetry(); } } void readMavlinkTelemetry() { mavlink_message_t incomingMessage; mavlink_status_t parsingStatus; while (ArduPilotSerial.available() > 0) { uint8_t standardByte = ArduPilotSerial.read(); if (mavlink_parse_char(MAVLINK_COMM_0, standardByte, &incomingMessage, &parsingStatus)) { if (incomingMessage.msgid == MAVLINK_MSG_ID_GLOBAL_POSITION_INT) { mavlink_global_position_int_t currentPosition; mavlink_msg_global_position_int_decode(&incomingMessage, &currentPosition); currentLat = (float)currentPosition.lat / MAVLINK_E7_TO_DEG; currentLon = (float)currentPosition.lon / MAVLINK_E7_TO_DEG; currentAlt = (float)currentPosition.alt / MM_TO_METERS; if (currentPosition.lat != 0 && currentPosition.lon != 0) { if (!isGpsFixAcquired) { Serial.println("\n[!] GPS Position Locked From ArduPilot!"); } isGpsFixAcquired = true; } } } } } void executeSpaceRadarScan() { Serial.printf("[RADAR] Scanning sky using active location: %.4f, %.4f\n", currentLat, currentLon); String queryURL = "https://api.n2yo.com/rest/v1/satellite/above/" + String(currentLat, 4) + "/" + String(currentLon, 4) + "/" + String(currentAlt, 1) + "/" + String(HORIZON_CONE_DEG) + "/" + String(FILTER_CATEGORY_ALL) + "/&apiKey=" + RADAR_API_KEY; HTTPClient client; client.begin(queryURL); if (client.GET() > 0) { DynamicJsonDocument memoryPool(32768); deserializeJson(memoryPool, client.getString()); int reportedCount = memoryPool["info"]["satcount"].as<int>(); if (reportedCount > 0 && memoryPool.containsKey("above")) { JsonArray rawCollection = memoryPool["above"]; trackedSatelliteCount = 0; for (size_t i = 0; i < rawCollection.size(); i++) { if (trackedSatelliteCount >= MAX_TRACKED_SATELLITES) break; activeRadarInventory[trackedSatelliteCount].catalogId = rawCollection[i]["satid"].as<uint32_t>(); String cleanName = rawCollection[i]["satname"].as<String>(); cleanName.trim(); memset(activeRadarInventory[trackedSatelliteCount].identifier, 0, 9); strncpy(activeRadarInventory[trackedSatelliteCount].identifier, cleanName.c_str(), 8); activeRadarInventory[trackedSatelliteCount].latE7 = rawCollection[i]["satlat"].as<float>() * DEG_TO_MAVLINK_E7; activeRadarInventory[trackedSatelliteCount].lonE7 = rawCollection[i]["satlng"].as<float>() * DEG_TO_MAVLINK_E7; activeRadarInventory[trackedSatelliteCount].altMm = rawCollection[i]["satalt"].as<float>() * KM_TO_MILLIMETERS; trackedSatelliteCount++; } Serial.printf("[RADAR] Tracking updated. Found %d satellites.\n", trackedSatelliteCount); } else { trackedSatelliteCount = 0; Serial.println("[RADAR] No satellites overhead right now."); } } else { Serial.println("[ERROR] Failed to communicate with N2YO API."); } client.end(); } void emitMavlinkTelemetry() { mavlink_message_t outboundMessage; uint8_t standardBuffer[MAVLINK_MAX_PACKET_LEN]; uint16_t frameLength; // 1. Send GCS Heartbeat mavlink_msg_heartbeat_pack(SYSTEM_ID_GROUND_STATION, COMPONENT_ID_ADS_B_SYSTEM, &outboundMessage, MAV_TYPE_GCS, MAV_AUTOPILOT_INVALID, 0, 0, 0); frameLength = mavlink_msg_to_send_buffer(standardBuffer, &outboundMessage); ArduPilotSerial.write(standardBuffer, frameLength); // Give hardware serial UART a tiny window to send the heartbeat before streaming arrays delay(MAVLINK_PACING_DELAY_MS); if (trackedSatelliteCount == 0) return; // 2. Paced loop over the satellite inventory array for (int idx = 0; idx < trackedSatelliteCount; idx++) { mavlink_msg_adsb_vehicle_pack( SYSTEM_ID_GROUND_STATION, COMPONENT_ID_ADS_B_SYSTEM, &outboundMessage, activeRadarInventory[idx].catalogId, activeRadarInventory[idx].latE7, activeRadarInventory[idx].lonE7, ADSB_ALTITUDE_TYPE_GEOMETRIC, activeRadarInventory[idx].altMm, 0, SATELLITE_SPEED_CMS, 0, activeRadarInventory[idx].identifier, ADSB_EMITTER_SPACE, 0, ADS_B_VALID_FLAGS, SQUAWK_CODE_SPACE ); frameLength = mavlink_msg_to_send_buffer(standardBuffer, &outboundMessage); ArduPilotSerial.write(standardBuffer, frameLength); /
  
  if (client.GET() > 0) {
    DynamicJsonDocument memoryPool(32768); 
    deserializeJson(memoryPool, client.getString());

    int reportedCount = memoryPool["info"]["satcount"].as<int>();
    if (reportedCount > 0 && memoryPool.containsKey("above")) {
      JsonArray rawCollection = memoryPool["above"];
      trackedSatelliteCount = 0; 
      
      for (size_t i = 0; i < rawCollection.size(); i++) {
        if (trackedSatelliteCount >= MAX_TRACKED_SATELLITES) break;

        activeRadarInventory[trackedSatelliteCount].catalogId = rawCollection[i]["satid"].as<uint32_t>();
        
        String cleanName = rawCollection[i]["satname"].as<String>();
        cleanName.trim();
        memset(activeRadarInventory[trackedSatelliteCount].identifier, 0, 9);
        strncpy(activeRadarInventory[trackedSatelliteCount].identifier, cleanName.c_str(), 8);

        activeRadarInventory[trackedSatelliteCount].latE7 = rawCollection[i]["satlat"].as<float>() * DEG_TO_MAVLINK_E7;
        activeRadarInventory[trackedSatelliteCount].lonE7 = rawCollection[i]["satlng"].as<float>() * DEG_TO_MAVLINK_E7;
        activeRadarInventory[trackedSatelliteCount].altMm = rawCollection[i]["satalt"].as<float>() * KM_TO_MILLIMETERS;

        trackedSatelliteCount++;
      }
      Serial.printf("[RADAR] Tracking updated. Found %d satellites.\n", trackedSatelliteCount);
    } else {
      trackedSatelliteCount = 0;
      Serial.println("[RADAR] No satellites overhead right now.");
    }
  } else {
    Serial.println("[ERROR] Failed to communicate with N2YO API.");
  }
  client.end();
}

void emitMavlinkTelemetry() {
  mavlink_message_t outboundMessage;
  uint8_t standardBuffer[MAVLINK_MAX_PACKET_LEN];
  uint16_t frameLength;

  // 1. Send GCS Heartbeat
  mavlink_msg_heartbeat_pack(SYSTEM_ID_GROUND_STATION, COMPONENT_ID_ADS_B_SYSTEM, &outboundMessage, MAV_TYPE_GCS, MAV_AUTOPILOT_INVALID, 0, 0, 0);
  frameLength = mavlink_msg_to_send_buffer(standardBuffer, &outboundMessage);
  ArduPilotSerial.write(standardBuffer, frameLength);
  
  // Give hardware serial UART a tiny window to send the heartbeat before streaming arrays
  delay(MAVLINK_PACING_DELAY_MS); 

  if (trackedSatelliteCount == 0) return;
  
  // 2. Paced loop over the satellite inventory array
  for (int idx = 0; idx < trackedSatelliteCount; idx++) {
    mavlink_msg_adsb_vehicle_pack(
      SYSTEM_ID_GROUND_STATION, COMPONENT_ID_ADS_B_SYSTEM, &outboundMessage,
      activeRadarInventory[idx].catalogId,                     
      activeRadarInventory[idx].latE7,                         
      activeRadarInventory[idx].lonE7,                         
      ADSB_ALTITUDE_TYPE_GEOMETRIC,                            
      activeRadarInventory[idx].altMm,                         
      0, SATELLITE_SPEED_CMS, 0,
      activeRadarInventory[idx].identifier,                    
      ADSB_EMITTER_SPACE, 0, ADS_B_VALID_FLAGS, SQUAWK_CODE_SPACE                                        
    );

    frameLength = mavlink_msg_to_send_buffer(standardBuffer, &outboundMessage);
    ArduPilotSerial.write(standardBuffer, frameLength);
    
    // THE FIX: Space out transmissions so the ESP32 TX serial buffer never caps out
    delay(MAVLINK_PACING_DELAY_MS); 
  }
}
