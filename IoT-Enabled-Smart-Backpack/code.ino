
 /* Uses MIFARE RFID card using RFID-RC522 reader
 * Uses MFRC522 - Library
 * -----------------------------------------------------------------------------------------
 *             MFRC522      Arduino       Arduino   Arduino    Arduino          Arduino
 *             Reader/PCD   Uno/101       Mega      Nano v3    Leonardo/Micro   Pro Micro
 * Signal      Pin          Pin           Pin       Pin        Pin              Pin
 * -----------------------------------------------------------------------------------------
 * RST/Reset   RST          9             5         D9         RESET/ICSP-5     RST
 * SPI SS      SDA(SS)      10            53        D10        10               10
 * SPI MOSI    MOSI         11 / ICSP-4   51        D11        ICSP-4           16
 * SPI MISO    MISO         12 / ICSP-1   50        D12        ICSP-1           14
 * SPI SCK     SCK          13 / ICSP-3   52        D13        ICSP-3           15
*/
//******************************************************************************************
//******************************************************************************************
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial RFID(2, 3);

#define Ready  13
#define Buz 4

char tag[]  = "1000CF4C7CEF"; // Replace with your Tag ID
char tag1[] = "100014285A76"; // Replace with your Tag ID
char tag2[] = "1000CFD1A4AA"; // Replace with your Tag ID
char tag3[] = "1000D00968A1"; // Replace with your Tag ID

char input[12];				
int count = 0;
boolean match = 0;			// A variable to store the Tag match status
boolean match1 = 0;      // A variable to store the Tag match status
boolean match2 = 0;      // A variable to store the Tag match status
boolean match3 = 0;      // A variable to store the Tag match status

int PF1 = 0;
int PF2 = 0;
int PF3 = 0;
int PF4 = 0;

int inn = 0;
int outt = 0;
unsigned long t = 0;

//******************************************************************************************************
//       SETUP CODE
//******************************************************************************************************
void setup()
 {
  Serial.begin(9600);   // Initiate a serial communication
  RFID.begin(9600);
  lcd.begin();  lcd.backlight();
  pinMode(Buz,OUTPUT); digitalWrite(Buz,HIGH); 
  pinMode(Ready,OUTPUT);  digitalWrite(Ready,HIGH);
  
  lcd.setCursor(0,0); lcd.print(" Smart backpack ");
  lcd.setCursor(0,1); lcd.print("& live tracking.");
  delay(5000);
  lcd.clear();

  lcd.setCursor(0,0);           // Sets the location
  lcd.print(" Scan your card.");
  lcd.setCursor(0,1); lcd.print("Objects:        ");
 }

//******************************************************************************************************
//    MAIN LOOP
//******************************************************************************************************
void loop()
 {  
  ReadRFID();
  if(PF1 == 1)  { Serial.println("Dress FOUND"); }
  else  { Serial.println("Dress REMOVED"); } 

  if(PF2 == 1)  { Serial.println("Laptop FOUND"); }
  else  { Serial.println("Laptop REMOVED"); }

  if(PF3 == 1)  { Serial.println("Charger FOUND"); }
  else  { Serial.println("Charger REMOVED"); }
  
  if(PF4 == 1)  { Serial.println("Books FOUND \n"); }
  else  { Serial.println("Books REMOVED \n"); }
  delay(2000);
 }

//**********************************************************************************
//**********************************************************************************
void ReadRFID()
 {
   digitalWrite(Ready,HIGH);
	  if(RFID.available())      // check serial data ( RFID reader)
	    {        
       digitalWrite(Ready,LOW);
		   count = 0; 
		   while(RFID.available() && count < 12) 
		      {
			     input[count] = RFID.read();     // Read 1 Byte of data and store it in the input[] variable
			     count++; 
			     delay(5);
		      } 
       Serial.print(input);
       Match(); 
       Compar();
      }
	}
//--------------------------------------------------------------------------------------------------------   
		/* When the counter reaches 12 (the size of the ID) we stop and compare each value 
		    of the input[] to the corresponding stored value */
//--------------------------------------------------------------------------------------------------------       
void Match()	
  {
	 if(count == 12) // 
     {
			count = 0; // reset counter varibale to 0
			match = 1;
      match1 = 1;
      match2 = 1;
      match3 = 1;
			while(count < 12 && match != 0)  
			   {
				  if(input[count] == tag[count])
            match = 1;             
          else
            match = 0; count++; 
			   }  count = 0;
//--------------------------------------------------------------------------------------------------------     
      while(count < 12 && match1 != 0)  
        {
         if(input[count] == tag1[count])
           match1 = 1;            
        
         else
           match1 = 0; count++; 
        }  count = 0;
//--------------------------------------------------------------------------------------------------------     
      while(count < 12 && match2 != 0)  
        {
         if(input[count] == tag2[count])
           match2 = 1;             
        
         else
           match2 = 0; count++; 
        }  count = 0;       
//--------------------------------------------------------------------------------------------------------     
      while(count < 12 && match3 != 0)  
        {
         if(input[count] == tag3[count])
           match3 = 1;             
        
         else
           match3 = 0; count++; 
        }  count = 0;
	   }
//---------------------------------------------------
   for(count = 0; count < 12; count++) 
    { input[count]= 'F'; }
   count = 0;
  }
 
//-------------------------------------------------------------------------------------------------------- 
void Compar()	
  {
	 if(match == 1) // If match variable is 1, then it means the tags match
		{
     PF1 = !PF1;  lcd.setCursor(0,0); lcd.print("    Success!    ");    
     if(PF1 == 1)  { lcd.setCursor(0,1); lcd.print("   Dress FOUND.   "); }
     else  {lcd.setCursor(0,1); lcd.print(" Dress REMOVED. "); }
     
     delay(3000); lcd.clear();
     lcd.setCursor(0,0); lcd.print(" Scan your card.");
		}
//----------------------------------------------------------------------------------------
  else if(match1 == 1) // If match variable is 1, then it means the tags match
    {
     PF2 = !PF2;  lcd.setCursor(0,0); lcd.print("    Success!    ");
     if(PF2 == 1)  { lcd.setCursor(0,1); lcd.print("  Laptop FOUND  "); }
     else  {lcd.setCursor(0,1); lcd.print(" Laptop REMOVED."); }
      delay(3000); lcd.clear();
     lcd.setCursor(0,0); lcd.print(" Scan your card.");
     }
//----------------------------------------------------------------------------------------
   else if(match2 == 1) // If match variable is 1, then it means the tags match
    {
     PF3 = !PF3;  lcd.setCursor(0,0); lcd.print("    Success!    ");
     if(PF3 == 1)  { lcd.setCursor(0,1); lcd.print(" Charger FOUND. "); }
     else  {lcd.setCursor(0,1); lcd.print(" Charger REMOVED"); }
     delay(3000); lcd.clear();
     lcd.setCursor(0,0); lcd.print(" Scan your card.");         
    }
//----------------------------------------------------------------------------------------
   else if(match3 == 1) // If match variable is 1, then it means the tags match
    {
     PF4 = !PF4;  lcd.setCursor(0,0); lcd.print("    Success!    ");
     if(PF4 == 1)  { lcd.setCursor(0,1); lcd.print("  Books FOUND.  "); }
     else  {lcd.setCursor(0,1); lcd.print(" Books REMOVED. "); }
     delay(3000); lcd.clear();
     lcd.setCursor(0,0); lcd.print(" Scan your card.");        
    }
//--------------------------------------------------------------------------------------------------------    
	 else
		  {
       lcd.clear();
       lcd.setCursor(0,0);   lcd.print("Access Denied...");
		  }
  }

//*********************************************************************************************************
