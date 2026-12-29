/*
  user_config_override.h - user configuration overrides my_user_config.h for Tasmota

  Copyright (C) 2021  Theo Arends

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _USER_CONFIG_OVERRIDE_H_
#define _USER_CONFIG_OVERRIDE_H_

/*****************************************************************************************************\
 * USAGE:
 *   To modify the stock configuration without changing the my_user_config.h file:
 *   (1) copy this file to "user_config_override.h" (It will be ignored by Git)
 *   (2) define your own settings below
 *
 ******************************************************************************************************
 * ATTENTION:
 *   - Changes to SECTION1 PARAMETER defines will only override flash settings if you change define CFG_HOLDER.
 *   - Expect compiler warnings when no ifdef/undef/endif sequence is used.
 *   - You still need to update my_user_config.h for major define USE_MQTT_TLS.
 *   - All parameters can be persistent changed online using commands via MQTT, WebConsole or Serial.
\*****************************************************************************************************/

/*
Examples :

// -- Master parameter control --------------------
#undef  CFG_HOLDER
#define CFG_HOLDER        4617                   // [Reset 1] Change this value to load SECTION1 configuration parameters to flash

// -- Setup your own Wifi settings  ---------------
#undef  STA_SSID1
#define STA_SSID1         "YourSSID"             // [Ssid1] Wifi SSID

#undef  STA_PASS1
#define STA_PASS1         "YourWifiPassword"     // [Password1] Wifi password

// -- Setup your own MQTT settings  ---------------
#undef  MQTT_HOST
#define MQTT_HOST         "your-mqtt-server.com" // [MqttHost]

#undef  MQTT_PORT
#define MQTT_PORT         1883                   // [MqttPort] MQTT port (10123 on CloudMQTT)

#undef  MQTT_USER
#define MQTT_USER         "YourMqttUser"         // [MqttUser] Optional user

#undef  MQTT_PASS
#define MQTT_PASS         "YourMqttPass"         // [MqttPassword] Optional password

// You might even pass some parameters from the command line ----------------------------
// Ie:  export PLATFORMIO_BUILD_FLAGS='-DUSE_CONFIG_OVERRIDE -DMY_IP="192.168.1.99" -DMY_GW="192.168.1.1" -DMY_DNS="192.168.1.1"'

#ifdef MY_IP
#undef  WIFI_IP_ADDRESS
#define WIFI_IP_ADDRESS     MY_IP                // Set to 0.0.0.0 for using DHCP or enter a static IP address
#endif

#ifdef MY_GW
#undef  WIFI_GATEWAY
#define WIFI_GATEWAY        MY_GW                // if not using DHCP set Gateway IP address
#endif

#ifdef MY_DNS
#undef  WIFI_DNS
#define WIFI_DNS            MY_DNS               // If not using DHCP set DNS IP address (might be equal to WIFI_GATEWAY)
#endif

#ifdef MY_DNS2
#undef  WIFI_DNS2
#define WIFI_DNS2           MY_DNS2              // If not using DHCP set DNS IP address (might be equal to WIFI_GATEWAY)
#endif

// !!! Remember that your changes GOES AT THE BOTTOM OF THIS FILE right before the last #endif !!!
*/


#define USE_MCP230xx                           // [I2cDriver22] Enable MCP23008/MCP23017 - Must define I2C Address in #define USE_MCP230xx_ADDR below - range 0x20 - 0x27 (+5k1 code)
      #define USE_MCP230xx_ADDR 0x27           // Enable MCP23008/MCP23017 I2C Address to use (Must be within range 0x20 through 0x26 - set according to your wired setup)
      #define USE_MCP230xx_OUTPUT              // Enable MCP23008/MCP23017 OUTPUT support through sensor29 commands (+2k2 code)
      #define USE_MCP230xx_DISPLAYOUTPUT       // Enable MCP23008/MCP23017 to display state of OUTPUT pins on Web UI (+0k2 code)

#define USE_SHT3X                              // [I2cDriver15] Enable SHT3x (I2C address 0x44 or 0x45) or SHTC3 (I2C address 0x70) sensor (+0k7 code)

#define USE_TCP_BRIDGE                         // Add support for Serial to TCP bridge (+1.3k code)

#define USE_RULES                              // Add support for rules (+8k code)
#define USE_EXPRESSION                         // Add support for expression evaluation in rules (+3k2 code, +64 bytes mem)  
#define SUPPORT_IF_STATEMENT                   // Add support for IF statement in rules (+4k2 code, -332 bytes mem)  
/*
#define USER_RULE1 "rule1 ON Power1#state=1 DO RuleTimer1 5 ENDON ON rules#timer=1 DO Backlog Power2 1;Power1 0 ENDON \
                          ON Power2#state=1 DO RuleTimer1 5 ENDON ON rules#timer=1 DO Backlog Power3 1;Power2 0 ENDON"
*/

/*
 Define the USER_BACKLOG to set the configuration loaded at startup.
 WLAN
 MQTT
 SetOption0  	  0: Der aktuelle Schaltzustand wird nicht gespeichert und der zuletzt herrschende Zustand wird nach einem Restart nicht eingenommen.
 I2C            Set GPIO4 to SDA(640) and GPIO5 to SCL(608) to autodetect supported I2C devices.
                ... alternatively you can use templates: https://tasmota.github.io/docs/Templates/#template-configuration-with-commands
Serial bridge: TCP Serial Bridge:  GPIO1: TCP TX (5088), GPIO3: TCP RX (5120), see https://tasmota.github.io/docs/Serial-to-TCP-Bridge/
*/
/*
#ifdef USER_BACKLOG
#undef  USER_BACKLOG
#endif

//#define USER_BACKLOG "<Any command separated by a semicolon (;)>"  // Add commands executed at firmware load or when command reset is executed

#define USER_BACKLOG "\
ssid1 BB@Home; \
gpio1 5088; gpio3 5120; tcpbaudrate 115200; tcpstart 8888;"
//mqtthost 192.168.178.38; mqttclient irrigation; mqttuser mqtt; topic Valve; \//
//SetOption0 0; \//
//gpio4 640; gpio5 608; \//
*/
#endif  // _USER_CONFIG_OVERRIDE_H_
