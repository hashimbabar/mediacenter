#include "stdio.h"
#include "stdlib.h"
#include "LPC17xx.h"
#include "KBD.h"
#include "GLCD.h"
#include "LED.h"

#define DELAY_2N 20

int xpos;
int ypos;
int size;
int direct = 0;
int prev_direct = 0;
int joystick_val = 0;
int joystick_prev_val = KBD_RIGHT;
char str[20],str1[20],str2[20],str3[20];
int snake[100][2];
int speed;
int xfood, yfood;
int collision = 0;
int border = 0;
int score = 0;

void delay (int count){
    count <<= DELAY_2N;
    while(count--);
}

void food(){
    int i;
    xfood = rand()%9;
    yfood = rand()%20;
    for(i=0;i<size;i++){
        if(xfood == snake[i][0] && yfood == snake[i][1])
            food();
    }
    // FOOD = RED
    GLCD_SetTextColor(Red);
    GLCD_DisplayChar(xfood,yfood,1,0x81);
}

void setbody(){
    int i;
    for(i=0;i<size;i++){
        switch(direct){
            case 0: snake[i][0] = xpos;     snake[i][1] = ypos-i; break;
            case 1: snake[i][0] = xpos;     snake[i][1] = ypos+i; break;
            case 2: snake[i][0] = xpos+i;   snake[i][1] = ypos;   break;
            case 3: snake[i][0] = xpos-i;   snake[i][1] = ypos;   break;
        }
    }
}

void addbody(){
    size++;
    score += 2;
    if(speed != 0) speed--;
}

void check(){
    int i;

    if(snake[0][0] == xfood && snake[0][1] == yfood){
        addbody();
        food();
    }

    for(i=1;i<size;i++){
        if(snake[0][0] == snake[i][0] && snake[0][1] == snake[i][1])
            collision = 1;
    }

    if(border == 1){
        if(snake[0][1] == 19 && snake[1][1] == 18) collision = 1;
        if(snake[0][1] == 0 && snake[1][1] == 1)   collision = 1;
        if(snake[0][0] == 9 && snake[1][0] == 8)   collision = 1;
        if(snake[0][0] == 0 && snake[1][0] == 1)   collision = 1;
    }
}

void updatebody(){
    int i;

    // Clear OLD positions (draw black background)
    GLCD_SetBackColor(Black);
    GLCD_SetTextColor(Green);

    // shift body
    for(i=size;i>0;i--){
        if(i-1 == 0){
            snake[0][0] = xpos;
            snake[0][1] = ypos;
        } else {
            GLCD_DisplayChar(snake[i-1][0], snake[i-1][1], 1, ' ');
            snake[i-1][0] = snake[i-2][0];
            snake[i-1][1] = snake[i-2][1];
        }
    }

    // draw head (LIME GREEN)
    GLCD_SetTextColor(Yellow);
    if(direct == 0)
        GLCD_DisplayChar(snake[0][0], snake[0][1], 1, 0x8B);
    else if(direct == 1)
        GLCD_DisplayChar(snake[0][0], snake[0][1], 1, 0x89);
    else if(direct == 2)
        GLCD_DisplayChar(snake[0][0], snake[0][1], 1, 0x87);
    else
        GLCD_DisplayChar(snake[0][0], snake[0][1], 1, 0x85);

    // draw body (GREEN)
    GLCD_SetTextColor(Green);
    for(i=1;i<size;i++){
        GLCD_DisplayChar(snake[i][0], snake[i][1], 1, 0x82);
    }

    delay(speed);
    check();
}

void direction(int joyval){

    switch(joyval){

        case KBD_UP:
            if (direct != 2){
                xpos--;
                if (xpos < 0) xpos = 9;
                direct = 3;
            }
            break;

        case KBD_DOWN:
            if (direct != 3){
                xpos++;
                if (xpos > 9) xpos = 0;
                direct = 2;
            }
            break;

        case KBD_LEFT:
            if (direct != 0){
                ypos--;
                if (ypos < 0) ypos = 20;
                direct = 1;
            }
            break;

        case KBD_RIGHT:
            if (direct != 1){
                ypos++;
                if (ypos > 20) ypos = 0;
                direct = 0;
            }
            break;

        default:
            switch(direct){
                case 0: ypos++; if(ypos>20) ypos=0; break;
                case 1: ypos--; if(ypos<0) ypos=20; break;
                case 2: xpos++; if(xpos>9) xpos=0; break;
                case 3: xpos--; if(xpos<0) xpos=9; break;
            }
            break;
    }

    updatebody();
}

void clearsnake(){
    int i;
    for(i=0;i<size;i++){
        snake[i][0] = 1;
        snake[i][1] = 1;
    }
}

int snakegame(){
    int joy_try;
    int highscore=0;
    int gameover, tryagain;
    char scores[54];
    int done=0;

    GLCD_Init();
    KBD_Init();
    LED_Init();

    while(!done){

        tryagain = 1;
        direct = 0;
        speed = 15;
        size = 2;
        xpos = 5;
        ypos = 10;
        collision = 0;
        border = 1;      // <-- ALWAYS ON
        score = 0;

        // --- REMOVED MENU SCREEN ---
        // Start directly with black screen
        GLCD_Clear(Black);
        GLCD_SetBackColor(Black);
        GLCD_SetTextColor(Green);

        setbody();
        food();

// ------------------------- //           built the snake game by storing all the snake segments in an array of coordinates.
// The code initializes LCD, joystick, and  starting  position.
//


        //       GAME LOOP // Food  generated randomly and the code checks if head’s coordinates = food’s
// if they do, it increases the size and speeds up the game.
        // -------------------------
        while(collision == 0) {
            joystick_val = get_button(); // In the main loop, it keeps calling get_button() to read the joystick,
            direction(joystick_val); //// and based on that it updates the direction variable.?

            GLCD_SetBackColor(Black);
            GLCD_SetTextColor(Yellow);
            sprintf(str, "      SCORE: %d", score);
            GLCD_DisplayString(0,0,1,(unsigned char *)str);
        }

        // -------------------------
        //     GAME OVER SCREEN
        // -------------------------
        GLCD_Clear(Red); //Then the code shifts the
// snake’s coordinates forward, updates the head position, and redraws everything on the GLCD.
        GLCD_SetBackColor(Red);
        GLCD_SetTextColor(White);

        if(score >= highscore)
            highscore = score;

        sprintf(scores, "SCORE:%d  HIGH:%d", score, highscore); // // collision check that compares the head’s coordinates to the walls and the rest of the array,
// and if any match, it triggers the game-over screen and the restart option

        GLCD_SetTextColor(Yellow);
        GLCD_DisplayString(0,0,0,(unsigned char *)scores); //

        GLCD_SetTextColor(White);
        GLCD_DisplayString(3,0,1,"     GAME OVER     ");
        GLCD_DisplayString(6,0,1,"    Play Again?  ");

        GLCD_SetTextColor(Cyan);
        GLCD_DisplayString(8,0,1," --> YES");
        GLCD_SetTextColor(White);
        GLCD_DisplayString(9,0,1,"     NO ");

        gameover = 0;

        while(gameover == 0){
            joy_try = get_button();
            switch(joy_try){
                case KBD_DOWN:
                    GLCD_SetTextColor(White);
                    GLCD_DisplayString(8,0,1,"     YES");
                    GLCD_SetTextColor(Cyan);
                    GLCD_DisplayString(9,0,1," --> NO ");
                    tryagain = 0;
                    break;

                case KBD_UP:
                    GLCD_SetTextColor(Cyan);
                    GLCD_DisplayString(8,0,1," --> YES");
                    GLCD_SetTextColor(White);
                    GLCD_DisplayString(9,0,1,"     NO ");
                    tryagain = 1;
                    break;

                case KBD_SELECT:
                    if(tryagain == 0){
                        GLCD_Clear(Black);
                        return 0; // exit game
                    }
                    if(tryagain == 1){
                        gameover = 1;
                        clearsnake();
                    }
                    break;
            }
        }

        delay(5);
    }

    return 0;
}

