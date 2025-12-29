/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "I2C_LCD_PCF8574.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

volatile int dir = 0;   // encoder turn flag
volatile int b1_pressed = 0;  // user button flag

typedef struct {
char character;
const char* morse;
}MorseConvert;

MorseConvert morseLookup[] = {      // Lookup table for all Morse Conversions.
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."},
    {'9', "----."}, {' ', " "}
};

static const uint16_t eeprom0 = 0xA4;  // eeprom address
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
const char* getMorse(char c) {  // function that gets and returns the morse value of a char
    for (int i = 0; i < sizeof(morseLookup)/sizeof(MorseConvert); i++) {
        if (morseLookup[i].character == c) {
            return morseLookup[i].morse;
        }
    }
    return NULL; // if not found
}

// function which returns the difficulty chosen
int RoundMaker(void) {
	int diff = 3;


		LCD_ClearDisplay();
		LCD_Position(0,0);
		LCD_PrintString("Maker");
		LCD_Position(1,0);
		LCD_PrintString("Ready?");

		do {
			 	  }while(b1_pressed == 0);

	b1_pressed = 0;
	dir = 1;

	do { // list controlled by encoder flag
		if (dir != 0) {
			diff = diff + dir;
			if (diff < 0) {
				diff = 3;
			}
			else if (diff > 3) {
			diff = 0;
			}

			LCD_ClearDisplay();
			switch(diff) {
				case 0:
					LCD_PrintString("Easy Mode");
					break;

				case 1:
					LCD_PrintString("Medium Mode");
					break;

				case 2:
					LCD_PrintString("Hard Mode");
					break;

				case 3:
					LCD_PrintString("Extreme Mode");
					break;

				default:
					LCD_PrintString("Bad Time");
					break;
			}
			dir = 0;
		}
	}while(b1_pressed == 0);
	b1_pressed = 0;

return diff;
}

// function returns Input choice chosen
int InputChoice(void){
	int input = 1;


			LCD_ClearDisplay();
			LCD_Position(0,0);
			LCD_PrintString("LCD or Term");


			do {
				 	  }while(b1_pressed == 0);

		b1_pressed = 0;
		dir = 1;

		do { // list controlled by encoder flag
			if (dir != 0) {
				input = input + dir;
				if (input < 0) {
					input = 1;
				}
				else if (input > 1) {
				input = 0;
				}

				LCD_ClearDisplay();
				switch(input) {
					case 0:
						LCD_PrintString("Terminal");
						break;

					case 1:
						LCD_PrintString("LCD");
						break;

					default:
						LCD_PrintString("Bad Time");
						break;
				}
				dir = 0;
			}
		}while(b1_pressed == 0);
		b1_pressed = 0;

	return input;

}

char ChooseAns(void) { // function with list that any number or character can be chosen from
	int number = 35;
	char Ans;

	b1_pressed = 0;
	dir = 1;

	do { // list controlled by encoder
		if (dir != 0) {
			number = number + dir;
			if (number < 0) {
				number = 35;
			}
			else if (number > 35) {
				number = 0;
			}

			LCD_ClearDisplay();
			switch(number) {
				case 0:
					LCD_PrintString("0"); Ans = '0';
					break;
				case 1:
					LCD_PrintString("1"); Ans = '1';
					break;
				case 2:
					LCD_PrintString("2"); Ans = '2';
					break;
				case 3:
					LCD_PrintString("3"); Ans = '3';
					break;
				case 4:
					LCD_PrintString("4"); Ans = '4';
					break;
				case 5:
					LCD_PrintString("5"); Ans = '5';
					break;
				case 6:
					LCD_PrintString("6"); Ans = '6';
					break;
				case 7:
					LCD_PrintString("7"); Ans = '7';
					break;
				case 8:
					LCD_PrintString("8"); Ans = '8';
					break;
				case 9:
					LCD_PrintString("9"); Ans = '9';
					break;
				case 10:
					LCD_PrintString("A"); Ans = 'A';
					break;
				case 11:
					LCD_PrintString("B"); Ans = 'B';
					break;
				case 12:
					LCD_PrintString("C"); Ans = 'C';
					break;
				case 13:
					LCD_PrintString("D"); Ans = 'D';
					break;
				case 14:
					LCD_PrintString("E"); Ans = 'E';
					break;
				case 15:
					LCD_PrintString("F"); Ans = 'F';
					break;
				case 16:
					LCD_PrintString("G"); Ans = 'G';
					break;
				case 17:
					LCD_PrintString("H"); Ans = 'H';
					break;
				case 18:
					LCD_PrintString("I"); Ans = 'I';
					break;
				case 19:
					LCD_PrintString("J"); Ans = 'J';
					break;
				case 20:
					LCD_PrintString("K"); Ans = 'K';
					break;
				case 21:
					LCD_PrintString("L"); Ans = 'L';
					break;
				case 22:
					LCD_PrintString("M"); Ans = 'M';
					break;
				case 23:
					LCD_PrintString("N"); Ans = 'N';
					break;
				case 24:
					LCD_PrintString("O"); Ans = 'O';
					break;
				case 25:
					LCD_PrintString("P"); Ans = 'P';
					break;
				case 26:
					LCD_PrintString("Q"); Ans = 'Q';
					break;
				case 27:
					LCD_PrintString("R"); Ans = 'R';
					break;
				case 28:
					LCD_PrintString("S"); Ans = 'S';
					break;
				case 29:
					LCD_PrintString("T"); Ans = 'T';
					break;
				case 30:
					LCD_PrintString("U"); Ans = 'U';
					break;
				case 31:
					LCD_PrintString("V"); Ans = 'V';
					break;
				case 32:
					LCD_PrintString("W"); Ans = 'W';
					break;
				case 33:
					LCD_PrintString("X"); Ans = 'X';
					break;
				case 34:
					LCD_PrintString("Y"); Ans = 'Y';
					break;
				case 35:
					LCD_PrintString("Z"); Ans = 'Z';
					break;

				default:
					LCD_PrintString("Bad Time");
					break;
			}
			dir = 0;
		}
	}while(b1_pressed == 0);
	b1_pressed = 0;

return Ans;
}


char EasyDiff(char ans) {

	char guess;
	char menu[] = "Pick a character:\r\n";
	uint8_t uart_in = 0;


	const char* morse = getMorse(ans);  // get morse of character
	int length = strlen(morse);

//convert morse code into LED blinks
	for (int i = 0; i < length; ++i) {  // output morse red = dot, green = dash.
		if(morse[i] == '.') {
			HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
			HAL_Delay(1000);
			HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);
			HAL_Delay(1000);
		}
	if (morse[i] == '-') {
		HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin, GPIO_PIN_SET);
		HAL_Delay(2000);
		HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin, GPIO_PIN_RESET);
		HAL_Delay(1000);
	}
}

	LCD_ClearDisplay();
	LCD_Position(0,0);
	LCD_PrintString("Guess On");
	LCD_Position(1,0);
	LCD_PrintString("Terminal");
	HAL_UART_Transmit(&huart1, menu, strlen(menu), HAL_MAX_DELAY);
    HAL_UART_Receive(&huart1, &uart_in, 1, HAL_MAX_DELAY);  // answer input through terminal

  guess = uart_in;

  return guess;
}

char MediumDiff (char ans) {
	char guess;


	const char* morse = getMorse(ans);
	int length = strlen(morse);

	//convert morse code into LED blinks
	for (int i = 0; i < length; ++i) {// output morse red = dot, green = dash.
		if(morse[i] == '.') {
			HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
			HAL_Delay(1000);
			HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);
			HAL_Delay(1000);
		}
	if (morse[i] == '-') {
		HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin, GPIO_PIN_SET);
		HAL_Delay(2000);
		HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin, GPIO_PIN_RESET);
		HAL_Delay(1000);
	}

}
	guess = ChooseAns(); // choose answer from list on LCD
	return guess;
}


char HardDiff(char ans) {
	char guess;
	char uart_in;
	char menu[] = "Pick a character:\r\n";

	const char* morse = getMorse(ans); // get morse of character
	int length = strlen(morse);

uint16_t step_seq[4][4] = {
        {1, 1, 0, 0},   //  0
        {0, 1, 1, 0},   // 1
        {0, 0, 1, 1},   //  2
        {1, 0, 0, 1}    //  3
    };

    const int half_rotation = 1024;

  for (int i = 0; i < length; ++i) {  // display morse through motor
	   if (morse[i] == '.') {
			//rotate ccw for dots
		   for (int i = 0; i < half_rotation; i++) {

	        int step = 3 - (i % 4);  // reverse order

		    HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin,step_seq[step][0]);
	        HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin,step_seq[step][1]);
	        HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin,step_seq[step][2]);
	        HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin,step_seq[step][3]);

	        HAL_Delay(2);
		    }
		}

    if (morse[i] == '-') {
    //rotate cw for dashs
    for (int i = 0; i < half_rotation; i++) {
        int step = i % 4;

        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin,step_seq[step][0]);
       	HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin,step_seq[step][1]);
       	HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin,step_seq[step][2]);
       	HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin,step_seq[step][3]);

        HAL_Delay(2);

	   }
	}
    HAL_Delay(1000);
}
    	HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin,GPIO_PIN_RESET);
    	HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin,GPIO_PIN_RESET);
    	HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin,GPIO_PIN_RESET);
    	HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin,GPIO_PIN_RESET);


    	LCD_ClearDisplay();
    	LCD_Position(0,0);
    	LCD_PrintString("Guess On");
    	LCD_Position(1,0);
    	LCD_PrintString("Terminal");
    	HAL_UART_Transmit(&huart1, menu, strlen(menu), HAL_MAX_DELAY);
    	HAL_UART_Receive(&huart1, &uart_in, 1, HAL_MAX_DELAY);// answer input through terminal

    	 guess = uart_in;

  return guess;
}

char ExtremeDiff(char ans) {

	char guess;

	const char* morse = getMorse(ans);
	int length = strlen(morse);

uint16_t step_seq[4][4] = {
        {1, 1, 0, 0},   //  0
        {0, 1, 1, 0},   // 1
        {0, 0, 1, 1},   //  2
        {1, 0, 0, 1}    //  3
    };

    const int half_rotation = 1024;

  for (int i = 0; i < length; ++i) { // display morse through motor
	   if (morse[i] == '.') {
			//rotate ccw for dots
		   for (int i = 0; i < half_rotation; i++) {

	        int step = 3 - (i % 4);  // reverse order

		      HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin,step_seq[step][0]);
	        HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin,step_seq[step][1]);
	        HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin,step_seq[step][2]);
	        HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin,step_seq[step][3]);

	        HAL_Delay(2);
		    }
		}

    if (morse[i] == '-') {
    //rotate cw for dashs
    for (int i = 0; i < half_rotation; i++) {
        int step = i % 4;

        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin,step_seq[step][0]);
       	HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin,step_seq[step][1]);
       	HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin,step_seq[step][2]);
       	HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin,step_seq[step][3]);

        HAL_Delay(2);

	   }
	}
    HAL_Delay(1000);
}
    	HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin,GPIO_PIN_RESET);
    	HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin,GPIO_PIN_RESET);
    	HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin,GPIO_PIN_RESET);
    	HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin,GPIO_PIN_RESET);

   //code for encoder logic
   guess = ChooseAns();  // choose answer through list on LCD
   return guess;
}

int ReadScore(int CurrentPlayer){ // read score of player 1 or 2 from eeprom
	uint8_t i2c_wr_buf[6];
	uint8_t i2c_rd_buf[2];
	int CurrentScore;

	i2c_wr_buf[0] = CurrentPlayer;
	HAL_I2C_Master_Transmit(&hi2c1, eeprom0, i2c_wr_buf, 1, HAL_MAX_DELAY);
	HAL_Delay(5);
	HAL_I2C_Master_Receive(&hi2c1, eeprom0, i2c_rd_buf, 1, HAL_MAX_DELAY);

	CurrentScore = i2c_rd_buf[0];
	return CurrentScore;
}

void WriteScore(int CurrentScore, int CurrentPlayer){ // write new score to eeprom
	uint8_t i2c_wr_buf[6];

	i2c_wr_buf[0] = CurrentPlayer;
	i2c_wr_buf[1] = CurrentScore;
	HAL_I2C_Master_Transmit(&hi2c1, eeprom0, i2c_wr_buf, 2, HAL_MAX_DELAY);
	HAL_Delay(5);

}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
// main variables
  char lcd_str[17];
  char test = '4';
  int dum = 0;
  int diff = 5;
  int input = 3;
  uint8_t uart_in = 0;
  char answer;
  char menu[] = "Pick a character:\r\n";
  char guess;

  int GameNumber = 1;


  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  LCD_Start();

 // cycles through all 256 addresses and sets them to the clear value for eeprom0

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  for(GameNumber; GameNumber < 10; GameNumber++){ // allows game to repeat infinitely

		  LCD_ClearDisplay();
		     LCD_Position(0,0);
		     LCD_PrintString("Morse-Ish");
		     LCD_Position(1,0);
		     LCD_PrintString("Press Start");

		    uint8_t i2c_wr_buf[2];
		 	uint8_t i2c_rd_buf[6];

			for(uint16_t addr = 0; addr < 256; addr++)  //set all eeprom to 0
			{
				i2c_wr_buf[0] = addr;   // memory address
				i2c_wr_buf[1] = 0x00;   // value to clear

			 HAL_I2C_Master_Transmit(&hi2c1, eeprom0, i2c_wr_buf, 2, HAL_MAX_DELAY);

				HAL_Delay(5);
			}  // cycles through all 256 addresses and sets them to the clear value for eeprom0

			int Player1 = 1;
			  int Player2 = 2;
			  int ScorePlayer1 = 0;
			  int ScorePlayer2 = 0;
			  int CurrentPlayer = 1;
			  int CurrentScorePlayer = 0;
			  int CurrentScoreGuesser = 0;
			  int CurrentGuesser = 2;
			  int RoundNumber = 1;
			  int GameNumber = 1;

	  while ((ScorePlayer1 < 3) && (ScorePlayer2 < 3)){ // repeat rounds until player reaches 3

  do {
		  }while(b1_pressed == 0);
				b1_pressed = 0;
/* USER CODE END WHILE */
  if(RoundNumber > 1){ // if not first round, prompt players to switch roles
	  LCD_ClearDisplay();
	  LCD_Position(0,0);
	  LCD_PrintString("Players");
	  LCD_Position(1,0);
	  LCD_PrintString("Switch");
	  do {
			  }while(b1_pressed == 0);
					b1_pressed = 0;
  }

  diff = RoundMaker(); // round maker

  input = InputChoice(); // choose term of LCD input

  if(input == 0){ // if input through terminal use UART
	 LCD_ClearDisplay();
		 LCD_Position(0,0);
		 LCD_PrintString("Enter Char");
		 LCD_Position(1,0);
		 LCD_PrintString("Through Terminal");

		HAL_UART_Transmit(&huart1, menu, strlen(menu), HAL_MAX_DELAY);

		uint8_t uart_in = 0;

		   // Wait for 1 character from UART (blocking)
		HAL_UART_Receive(&huart1, &uart_in, 1, HAL_MAX_DELAY);

		   // Store the received character
	   answer = (char)uart_in;

  }else if(input == 1){
	 answer = ChooseAns() ; // if input through list
  }


  //Game Starts

 //if EasyMode is Chosen
		if (diff == 0) {

				LCD_ClearDisplay();
				LCD_Position(0,0);
				LCD_PrintString("Easy Mode");
				LCD_Position(1,0);
				LCD_PrintString("LED, Keyboard");
		do {
			}while(b1_pressed == 0);
		b1_pressed = 0;
		guess = EasyDiff(answer); // function displays morse and returns guess


		}

		//if MediumMode is chosen
		if (diff == 1) {

			LCD_ClearDisplay();
			LCD_Position(0,0);
			LCD_PrintString("Medium Mode");
			LCD_Position(1,0);
			LCD_PrintString("LED, Encoder");
		do {
			}while(b1_pressed == 0);
		b1_pressed = 0;

		guess = MediumDiff(answer);// function displays morse and returns guess


		}

		//if HardMode is chosen
		if (diff == 2) {

			LCD_ClearDisplay();
			LCD_Position(0,0);
			LCD_PrintString("Hard Mode");
			LCD_Position(1,0);
			LCD_PrintString("Moter, KeyBoard");
		do {
			}while(b1_pressed == 0);
		b1_pressed = 0;

		guess = HardDiff(answer); // function displays morse and returns guess

		}

		//if ExtremeMode is chosen
		if (diff == 3) {

			LCD_ClearDisplay();
			LCD_Position(0,0);
			LCD_PrintString("Extreme Mode");
			LCD_Position(1,0);
			LCD_PrintString("Motor, Encoder");
		do {
			}while(b1_pressed == 0);
		b1_pressed = 0;

		guess = ExtremeDiff(answer);  // function displays morse and returns guess


		}



			// if answer is right guesser gets point
			if (guess == answer) {
				LCD_ClearDisplay();
				LCD_Position(0,0);
				LCD_PrintString("Correct!!");
				LCD_Position(1,0);
				LCD_PrintString("Guesser+1");
				 do {
						   }while(b1_pressed == 0);
				 b1_pressed = 0;
				CurrentScoreGuesser = ReadScore(CurrentGuesser);
				CurrentScoreGuesser++;
				WriteScore(CurrentScoreGuesser, CurrentGuesser);//write new score

			}// if guesser is wrong, maker gets point
			else if (guess != answer) {
				LCD_ClearDisplay();
				LCD_Position(0,0);
				LCD_PrintString("Incorrect!!");
				LCD_Position(1,0);
				LCD_PrintString("Maker+1");
				 do {
						 }while(b1_pressed == 0);
				 b1_pressed = 0;
				CurrentScorePlayer = ReadScore(CurrentPlayer);
				CurrentScorePlayer++;
				WriteScore(CurrentScorePlayer, CurrentPlayer); //write new score

			}
			if (RoundNumber % 2 == 1){
				ScorePlayer1 = CurrentScorePlayer;
				ScorePlayer2 = CurrentScoreGuesser;
			CurrentPlayer = Player2;
			CurrentGuesser = Player1;// switch player 1 and player 2 roles

			}else if (RoundNumber % 2 == 0){
			ScorePlayer1 = CurrentScoreGuesser;
			ScorePlayer2 = CurrentScorePlayer;
			CurrentPlayer = Player1;
			CurrentGuesser = Player2; // switch player 1 and player 2 roles
			}
			RoundNumber++;
			CurrentScorePlayer = 0;
			CurrentScoreGuesser = 0;

			ScorePlayer1 = ReadScore(Player1);
			ScorePlayer2 = ReadScore(Player2); // read current scores

			 snprintf(lcd_str, 16, "Player 1: %d", ScorePlayer1);
			 LCD_ClearDisplay();
			 LCD_Position(0,0);
			 LCD_PrintString(lcd_str);
			 snprintf(lcd_str, 16, "Player 2: %d", ScorePlayer2);
			 LCD_Position(1,0);
			 LCD_PrintString(lcd_str); // print scoreboard

	  }
	  // once a player reaches three points
	  LCD_ClearDisplay();
	  LCD_Position(0,0);
	  LCD_PrintString("GAME");
	  LCD_Position(1,0);
	  LCD_PrintString("OVER");

	 	do {
	 		 	  }while(b1_pressed == 0);
	 		 	  		b1_pressed = 0;
	 if(ScorePlayer1 == 3){
		 LCD_ClearDisplay();
		 LCD_Position(0,0);
		 LCD_PrintString("Player 1");
		 LCD_Position(1,0);
		 LCD_PrintString("Wins!");  //print if player 1 wins
		 do {
		 	 		 	  }while(b1_pressed == 0);
		 b1_pressed = 0;
	 }else if (ScorePlayer2 == 3){
		 LCD_ClearDisplay();
		 LCD_Position(0,0);
		 LCD_PrintString("Player 2");
		 LCD_Position(1,0);
		 LCD_PrintString("Wins!"); //print if player 2 wins
		 do {
		 	 		 	  }while(b1_pressed == 0);
		 b1_pressed = 0;
	 }

    /* USER CODE BEGIN 3 */
  }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1|RCC_PERIPHCLK_I2C1;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00201D2B;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 57600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, NCS_MEMS_SPI_Pin|EXT_RESET_Pin|LD3_Pin|LD6_Pin
                          |LD4_Pin|LD5_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : ENC_B_Pin ENC_A_Pin */
  GPIO_InitStruct.Pin = ENC_B_Pin|ENC_A_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : NCS_MEMS_SPI_Pin EXT_RESET_Pin LD3_Pin LD6_Pin
                           LD4_Pin LD5_Pin */
  GPIO_InitStruct.Pin = NCS_MEMS_SPI_Pin|EXT_RESET_Pin|LD3_Pin|LD6_Pin
                          |LD4_Pin|LD5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : MEMS_INT2_Pin */
  GPIO_InitStruct.Pin = MEMS_INT2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(MEMS_INT2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PA2 PA3 PA6 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF3_TSC;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF3_TSC;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : I2C2_SCL_Pin I2C2_SDA_Pin */
  GPIO_InitStruct.Pin = I2C2_SCL_Pin|I2C2_SDA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF1_I2C2;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : SPI2_SCK_Pin SPI2_MISO_Pin SPI2_MOSI_Pin */
  GPIO_InitStruct.Pin = SPI2_SCK_Pin|SPI2_MISO_Pin|SPI2_MOSI_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF0_SPI2;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
