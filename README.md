# LED-Message-Board# LED Message Board – Communication Module Proof of Concept

This repository contains the implementation for the Communication Module of the Electronic Message Board proof-of-concept and the PoC Control Module's files.

## Overview
The Communication Module allows a user to submit a message less than 30 characters and a color out of 7 color options through a web interface. The data is published to an MQTT broker and received by an ESP32-S3 microcontroller operating in Wi-Fi Station mode.

## Files
- `index.html` – Web interface hosted on GitHub Pages. Publishes a JSON payload containing the message and color to the MQTT topic.
- `esp32POC.ino` – ESP32-S3 Arduino sketch. Connects to Wi-Fi, subscribes to the MQTT topic, and prints received messages to the Serial Monitor.
-All other file types are code for the Control Module

##Setup

Web UI
1. Open web UI in browser access via GitHub Pages.
2. Enter EMQX broker credentials (host, username, password) in the script section if not already configured.
3. Enter a message and select a color, then click Send Message.

### ESP32 Firmware
1. Open `esp32POC.ino` in the Arduino IDE.
2. Install the ESP32 board package and the PubSubClient library.
3. Update the Wi-Fi SSID, password, and EMQX credentials in the sketch.
4. Select **ESP32S3 Dev Module** as the board.
5. Upload the sketch and open the Serial Monitor at 115200 baud.

## Testing
Successful operation is confirmed when:
- The web interface shows “Message sent: ”
- The ESP32 Serial Monitor displays the received JSON payload on the topic `messageboard/data`

## Broker
EMQX Cloud Serverless (free tier)  
Topic: `messageboard/data`
