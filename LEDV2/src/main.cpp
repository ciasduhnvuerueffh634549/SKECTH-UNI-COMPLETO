/**
 * @file main.cpp 
 * @brief  Lezione 1  

 */

#include "Config.h"

//////////////////////// GLOBAL VARIABLE DEFS ///////////////

int 		bufferOccupation = 0;	
char    command[COMMAND_BUFFER_SIZE];

#ifdef USE_WIFI	
  int	          wifiMode      = INVALID_WIFI_MODE;
  WiFiMulti     multiHandler;
  WiFiServer 		server( SERVER_PORT );
  WiFiClient    clientOfServer, clientToRemoteServer;

  bool 					serverConnected = false, clientConnected = false;
#endif

#ifdef USE_LCD
#define NumRows 16
#define NumCols 2
#define I2C_Bus 0x27
LiquidCrystal_I2C lcd(I2C_Bus, NumRows, NumCols);  // set the LCD address to 0x27 for a 16 chars and 2 line display
#endif//USE_LCD

#ifdef USE_SERVO
  Servo demoServo;
#endif

//////////////////////////////////////////////////////////////
void setup() 
{
  Serial.begin( 9600 );

  //////////////////////// LED Init 
  #ifdef USE_LED
  if ( LEDInit( LEDPIN ) == 0)
  {
    Serial.println("LED Init ....................... OK");
  } 
  else 
  {
    Serial.println("LED Init ....................... FAILED");
  }
  #endif // USE_LED

////////////////////////// LCD display init
#ifdef USE_LCD
Serial.println("Inizializzo LCD...");
LCD_Init(NumRows, NumCols);
Serial.println("LCD Init............................OK");
LCD_Test(); delay(2000); LCD_Clear();
#endif //USE_LCD

  //////////////////////// WiFi Init 
  #ifdef USE_WIFI
  bool wifiOK = WiFiInit( EXT_WIFI_CLIENT_MODE );
  /// Connects to external wifi if required
  if (wifiOK && wifiMode == EXT_WIFI_CLIENT_MODE)
  {
    wifiOK = WiFiConnectToAP( );
  }
  if ( wifiOK )
  {
    Serial.println("WiFi Init ...................... OK");
		#ifdef USE_LED
		LEDflash(LED_BUILTIN, 2, 1000);
		#endif
  } 
  else 
  {
    Serial.println("WiFi Init ...................... FAILED");
		#ifdef USE_LED
		LEDflash(LED_BUILTIN, 2, 100);
		#endif
  }
    #ifdef SERVER_MODE
      /// Starts server listening
      WiFiServerStart();
      Serial.print("Server Init .................... OK ");
      Serial.println(" (" + String(SERVER_PORT) +")");
    #endif
  #endif // USE_WIFI

  //////////////////////// Servo Init
  #ifdef USE_SERVO
    if ( ServoInit( SERVO_PIN ) == 0)
  {
    Serial.println("SERVO Init .................... OK");
  } 
  else 
  {
    Serial.println("SERVO Init .................... FAILED");
  }
  
  #endif// USE_SERVO

  //////////////////////// BUTTON Init 
  #ifdef USE_BUTTON
  if ( ButtonInit( BUTTONPIN ) == 0)
  {
    Serial.println("Button Init .................... OK");
  } 
  else 
  {
    Serial.println("Button Init .................... FAILED");
  }
  #endif // USE_BUTTON

  ServoTest();
  //while(1);
}

/////////////////////////////////////////////////
void loop() 
{ 
  bool commandPresent = false;
  uint16_t potValue;

  potValue = analogRead(POT_PIN);
  Serial.println(potValue);
  #ifdef USE_LCD
  LCD_Write(1, 4, "              ");
  LCD_Write(1, 4, String(potValue).c_str());
  #endif
  delay(100);

  #ifdef USE_SERVO
  int angle = map(potValue, 0, 4096, ENDSTOP_LOW, ENDSTOP_HIGH);
  ServoSetAngle (angle);
  #endif

  #ifdef SERVER_MODE
    /// Verifies incoming connections
    WiFiServerCheckNewConnection();

    /// Receives and stores incoming commands if connected
    if ( 	WiFiServerCheckIncomingCommand() )
      commandPresent = true;
  #endif

  #ifdef CLIENT_MODE
    #ifdef USE_BUTTON
    if (ButtonPressed(BUTTONPIN))
    {
      WiFiClientConnectToServer("192.168.1.105", SERVER_PORT);
      if (clientConnected)
      {
        WiFiClientTransmitToServer( "O$" );
        delay(1000);
        WiFiClientTransmitToServer( "Q$" );
        delay(1000);
        WiFiClientDisconnectFromServer();
      }
    }
    #endif
  #endif

  
  /// Possibly parses received command
 if (commandPresent)
    ProcessCommand( );
}

