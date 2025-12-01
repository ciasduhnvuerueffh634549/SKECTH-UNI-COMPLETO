/**
 * @file 		Config.h 
 * @brief   Configuration file for embedded system  

 */

#include <Arduino.h>

#undef USE_LCD
#define USE_LCD

#undef   USE_LED
#define  USE_LED

#undef   USE_BUTTON
#define  USE_BUTTON


#define 	USE_WIFI
#undef 		USE_WIFI

#ifdef USE_WIFI
	#define		SERVER_MODE
	#define   CLIENT_MODE
#else
	#undef		SERVER_MODE
	#undef    CLIENT_MODE
#endif

#undef USE_POT
#define USE_POT

#undef 		USE_SERVO
#define 	USE_SERVO


////////////////////////// COMMON SECTION ///////////////////
#define 			END_COMMAND_MARKER			'$'
#define				COMMAND_BUFFER_SIZE			32
extern char 	command[COMMAND_BUFFER_SIZE];
extern int 		bufferOccupation;	
void 					ProcessCommand( );

////////////////////////// LED SECTION //////////////////////
#ifdef USE_LED

int 	LEDInit( int pin );
void	LEDon( int pin );
void  LEDoff( int pin );
void 	LEDflash(int pin, int durationSec, int timelapMs = 1000 );
bool	LEDTest( int pin );

#endif // USE_LED
//////////////////////////////////////////////////////////////

///////////////////////// LCD SECTION/ ///////////////////////
#ifdef USE_LCD

#include <LiquidCrystal_I2C.h>

extern LiquidCrystal_I2C lcd; 

bool LCD_Init(int rows, int cols);
void LCD_Write(int row, int col, const char * message);
void LCD_Clear();
void LCD_SetCursor(int row, int col);
void LCD_Test();
#endif //USE_LCD
//////////////////////////////////////////////////////////////

/////////////////////////// BUTTON SECTION ///////////////////
#ifdef USE_BUTTON

int  ButtonInit( const int pin );
bool ButtonPressed( const int pin );
bool ButtonTest( int pin );

#endif // USE_BUTTON
//////////////////////////////////////////////////////////////

/////////////////////////// WIFI  SECTION ///////////////////
#ifdef USE_WIFI

	#include <WiFi.h>
	#include <WiFiAP.h>
	#include <WiFiMulti.h>
	#include "arduino_secrets.h"

	#define 	INVALID_WIFI_MODE			0
	#define		AP_MODE								1
	#define		EXT_WIFI_CLIENT_MODE	2

	extern int						wifiMode;
	extern WiFiMulti 			multiHandler;
	extern WiFiClient     clientOfServer, clientToRemoteServer;
	extern bool 					serverConnected, clientConnected;

	#ifdef SERVER_MODE
		#define		SERVER_PORT								11777
		extern WiFiServer 		server;
	#endif
	#ifdef CLIENT_MODE
		#define 	NUM_RECONNECTION_TRIALS		5
		#define		REMOTE_SERVER_PORT				11777
	#endif

	bool WiFiInit( int wifiMod );
	bool WiFiConnectToAP( const char * ssid = 0, const char * password = 0 );
	bool WiFiInitAP( const char * ssid, const char * password );

	/// @brief  Server op
	void WiFiServerStart( );
	void WiFiServerShutdown( );
	bool WiFiServerCheckNewConnection();
	bool WiFiServerCheckIncomingCommand();
	
	/// @brief  Client op
	bool WiFiClientConnectToServer( const char * serverIP, int serverPortNum );
	void WiFiClientDisconnectFromServer( );
	bool WiFiClientTransmitToServer( String message );

	bool WiFiTest();

#endif // USE_WIFI
//////////////////////////////////////////////////////////////

////////////////////////// SERVO SECTION //////////////////////
#ifdef USE_SERVO

#include <ESP32Servo.h>

#define ENDSTOP_LOW 10
#define ENDSTOP_HIGH 70

extern Servo demoServo;

bool ServoInit( int servopin );
void ServoSetAngle(int angleDeg);
void ServoTest();

#endif // USE_SERVO
//////////////////////////////////////////////////////////////

////////////////////////// PIN DEFINITIONS ///////////////////

#ifdef USE_LED
#define LEDPIN 			32						/// Status LED pin
#endif 
#ifdef USE_BUTTON
#define BUTTONPIN 	26					/// Interface button pin
#endif
#ifdef USE_POT
#define POT_PIN 25
#endif
#ifdef USE_SERVO
#define SERVO_PIN 33
#endif

//////////////////////////////////////////////////////////////

