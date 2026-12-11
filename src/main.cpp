//
//  main.cpp
//  Project
//
//  Created by Team LuminaX :>
//

#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <iostream>
#include <string> // for string
#include <cstdlib> // for system()
#include <stdlib.h>
#include <math.h>


/*
====================================================
USER MANUAL - Time Switch Escape City
====================================================
Hello there, welcome to our project!
 
Below are the instructions to run and play the game.
 
HOW TO RUN:
1. Open the project in Xcode.
2. Make sure all .bmp and .wav files are inside the assets folder,
   and set the working directory to the project root.
3. Build and run the program.

CONTROLS:
- ENTER key -> Start game / Continue
- Arrow keys -> Move player

GAMEPLAY:
- Solve the puzzle in each time period.
- Reach the portal to move to the next stage.
- Avoid enemies and wrong answers.

====================================================
*/


using namespace std;


// =============================================================================
// GLOBAL VARIABLES & GAME STATE
// =============================================================================

// keeps track of which scene we are in
int currentScene = 0;        // 0: Intro, 1: Past, 2: Present, 3: Future, 4: End

// player position
float playerX = 50.0f;
float playerY = 50.0f;

// popup state (fail / success)
int popupStatus = 0;

GLuint aiTexture;            // Texture for 2050s AI Glitch
GLuint bugTexture;           // Texture for the 1940s Bug
GLuint virusTexture;         // Texture for the 2020s Malware
GLuint introBgTexture;        // texture for intro background
int lastScene = -1;               // remembers the last scene
bool introSoundPlayed = false; // prevents intro sound from repeating every frame


// =============================================================================
// CORE UTILITY FUNCTIONS (DRAWING & TEXTURES)
// =============================================================================

// draw a solid rectangle
void MySquare(float x, float y, float width, float height, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

// draw a line
void MyLine(float x1, float y1, float x2, float y2, float r, float g, float b) {
    glColor3f(r, g, b);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

// display text on screen
void drawText(float x, float y, string text, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (int i = 0; i < text.length(); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

// center text inside a box *
void drawCenteredTextX(float boxX, float boxWidth,
                       float y, string text,
                       float r, float g, float b) {

    int textWidth = 0;

    for (int i = 0; i < text.length(); i++) {
        textWidth += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, text[i]);
    }

    float textX = boxX + (boxWidth - textWidth) / 2.0f;

    drawText(textX, y, text, r, g, b);
}

// Texture Loading Function (From Dr.'s Lab 6)
GLuint LoadTexture(const char * filename, int width, int height) {
    GLuint texture;
    unsigned char * data;
    FILE * file;
    file = fopen(filename, "rb");
    if (file == NULL) {
        cout << "Unable to open the image file" << endl;
        exit(0);
    }
    
    // allocate memory
    data = (unsigned char *)malloc(width * height * 3);
    fread(data, width * height * 3, 1, file);
    fclose(file);
    
    // fix colors (BMP format)
    for(int i = 0; i < width * height; ++i) {
        int index = i * 3;
        unsigned char B, R;
        B = data[index];
        R = data[index+2];
        data[index] = R;
        data[index+2] = B;
    }
    
    // create texture
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    
    free(data);
    return texture;
}

// load all textures used in project
void loadMyTextures() {
    // Load 1940s Hardware Bug (Moth)
    bugTexture = LoadTexture("assets/m1.bmp", 480, 415);
    // Load 2020s Malware (Petya Skull)
    virusTexture = LoadTexture("assets/m2.bmp", 1280, 1280);
    introBgTexture = LoadTexture("assets/intro_bg.bmp", 800, 600);
}

// play sound depending on OS
void playSound(string fileName) {
#ifdef __APPLE__
    string command = "afplay \"" + fileName + "\" &";
    system(command.c_str());
#else
    string command = "start \"\" \"" + fileName + "\"";
    system(command.c_str());
#endif
}

// play sound when scene changes
void playSceneSound() {
    if (currentScene != lastScene) {

        if (currentScene == 0) {
            if (!introSoundPlayed) {
                playSound("assets/intro.wav");
                introSoundPlayed = true;
            }
        }
        else if (currentScene == 1) {
            playSound("assets/past.wav");
        }
        else if (currentScene == 2) {
            playSound("assets/present.wav");
        }
        else if (currentScene == 3) {
            playSound("assets/future.wav");
        }
        

        lastScene = currentScene;
    }
}

// =============================================================================
// CHARACTER & REUSABLE GAME OBJECTS
// =============================================================================

// Draws the player character (Scientist/Time Traveler)
void drawPlayer() {
    MySquare(playerX, playerY, 20, 30, 0.9f, 0.9f, 1.0f);        // Body
    MySquare(playerX + 4, playerY + 30, 12, 12, 0.8f, 0.8f, 0.9f); // Head
    MySquare(playerX - 6, playerY + 10, 6, 15, 0.7f, 0.7f, 0.8f);  // Left Arm
    MySquare(playerX + 20, playerY + 10, 6, 15, 0.7f, 0.7f, 0.8f); // Right Arm
    MySquare(playerX + 2, playerY - 10, 6, 10, 0.4f, 0.2f, 0.6f);  // Left Leg
    MySquare(playerX + 12, playerY - 10, 6, 10, 0.4f, 0.2f, 0.6f); // Right Leg
}

// =============================================================================
// SCENE 0: INTRO SCREEN
// =============================================================================

// draw textured background
void drawBackground(GLuint texture) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex2f(0, 0);
        glTexCoord2f(1, 0); glVertex2f(800, 0);
        glTexCoord2f(1, 1); glVertex2f(800, 600);
        glTexCoord2f(0, 1); glVertex2f(0, 600);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

// intro screen
void drawIntro() {
    
    glClear(GL_COLOR_BUFFER_BIT);
    drawBackground(introBgTexture);

   
    MySquare(200, 240, 400, 180, 0.0f, 0.0f, 0.0f); // dark box
    drawCenteredTextX(200, 400, 320,
                      "Time-Switch Escape City: Computing Evolution",
                      1.0f, 1.0f, 1.0f);

    drawCenteredTextX(200, 400, 260,
                      "Press ENTER to Start",
                      0.6f, 0.8f, 1.0f);
    
    
}

// =============================================================================
// SCENE 1: THE PAST (1940s MAINFRAME ERA)
// =============================================================================

// Environment Object: 1940s Mainframe Computer
void drawMainframe(float x, float y) {
    MySquare(x, y, 100, 200, 0.4f, 0.3f, 0.2f);           // Chassis
    MySquare(x + 20, y + 140, 60, 40, 0.1f, 0.1f, 0.1f);  // Tape Reel
    MySquare(x + 20, y + 20, 60, 100, 0.3f, 0.2f, 0.15f); // Panel
    MySquare(x + 30, y + 90, 10, 10, 0.8f, 0.8f, 0.8f);   // Button
    MySquare(x + 60, y + 90, 10, 10, 0.8f, 0.8f, 0.8f);   // Button
    MyLine(x + 30, y + 50, x + 70, y + 50, 0.1f, 0.1f, 0.1f); // Slot
}

// Goal Object: IBM Punch Card (Drawn with Primitives)
void drawPunchCard(float x, float y) {
    MySquare(x, y, 60, 100, 0.9f, 0.85f, 0.7f); // Paper base
    // Random punch holes
    MySquare(x + 10, y + 80, 8, 4, 0.1f, 0.1f, 0.1f);
    MySquare(x + 30, y + 80, 8, 4, 0.1f, 0.1f, 0.1f);
    MySquare(x + 20, y + 65, 8, 4, 0.1f, 0.1f, 0.1f);
    MySquare(x + 40, y + 65, 8, 4, 0.1f, 0.1f, 0.1f);
    MySquare(x + 10, y + 50, 8, 4, 0.1f, 0.1f, 0.1f);
    MySquare(x + 30, y + 35, 8, 4, 0.1f, 0.1f, 0.1f);
    MySquare(x + 10, y + 20, 8, 4, 0.1f, 0.1f, 0.1f);
}

// past scene
void drawPast() {
    glClearColor(0.7f, 0.6f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    drawText(20, 550, "1940s: Computers were giant Mainframes programmed with Punch Cards.", 0.2f, 0.1f, 0.1f);
    drawText(20, 520, "MISSION: Deliver the card. Avoid the literal hardware 'Bug'!", 0.2f, 0.1f, 0.1f);
    
    drawMainframe(300, 0);
    drawMainframe(500, 300);
    
    // Draw Enemy: The Moth (Hardware Bug Texture)
    glPushMatrix();
    glTranslatef(400.0f, 250.0f, 0.0f);
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f); // we used rotation here
    
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, bugTexture);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(-45, -45);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(45, -45);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(45, 45);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(-45, 45);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    
    drawPunchCard(700, 50); // Goal
    drawPlayer();
}



// =============================================================================
// SCENE 2: THE PRESENT (2020s DATA CENTER ERA)
// =============================================================================

// Environment Object: Modern Server Rack
void drawServerRack(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(1.0f, 3.0f, 1.0f); // we used scaling here
    MySquare(0, 0, 40, 100, 0.2f, 0.3f, 0.5f);  // Rack Chassis
    MySquare(5, 10, 30, 20, 0.1f, 0.1f, 0.2f); // Server Unit
    MySquare(10, 15, 5, 5, 0.0f, 0.8f, 0.0f);  // LED Light
    glPopMatrix();
}

void drawPresent() {
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    drawText(20, 550, "2020s: Data lives in sleek Server Racks and the Cloud.", 0.8f, 0.9f, 1.0f);
    drawText(20, 520, "MISSION: Upload data to the Cloud. Avoid Malware!", 0.8f, 0.9f, 1.0f);
    
    drawServerRack(280, 50);
    drawServerRack(420, 50);
    
    // --- Enemy: Malware (Raised Position) ---
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, virusTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(380, 330); // Raised Y from 230 to 330
        glTexCoord2f(1.0f, 0.0f); glVertex2f(480, 330);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(480, 430);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(380, 430);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    // --- Goal: Cloud (Rectangular with Black Line) ---
    // The Light Blue Rectangle
    MySquare(680, 350, 100, 120, 0.8f, 0.95f, 1.0f);
    // The Black Line near the top (as in your image)
    MyLine(690, 450, 770, 450, 0.0f, 0.0f, 0.0f);
    
    drawPlayer();
}


// =============================================================================
// SCENE 3: THE FUTURE GATE (AI CHALLENGE)
// =============================================================================

void drawDoor(float x, float y, string label, float r, float g, float b) {
    MySquare(x, y, 80, 120, r, g, b);
    drawText(x + 30, y + 50, label, 1.0f, 1.0f, 1.0f);
}

void drawFuture() {
    glClearColor(0.05f, 0.05f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // AI-themed Question
    drawText(50, 500, "FUTURE TECH: Which technology mimics the human brain in AI?", 0.4f, 1.0f, 0.9f);
    drawText(50, 460, "A) Hard Drive     B) CPU Fan     C) Neural Networks", 0.7f, 0.8f, 1.0f);
   

    // Draw Three Doors with the SAME color (Dark Blue Neon)
    float doorR = 0.1f, doorG = 0.2f, doorB = 0.4f;
    
    drawDoor(200, 250, "A", doorR, doorG, doorB);
    drawDoor(400, 250, "B", doorR, doorG, doorB);
    drawDoor(600, 250, "C", doorR, doorG, doorB); // Correct answer, but same color!
    
    drawPlayer();
}


// =============================================================================
// SCENE 4: ENDING
// =============================================================================

void drawEnd() {
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    MySquare(200, 200, 400, 200, 0.1f, 0.1f, 0.15f);
    drawCenteredTextX(200, 400, 320,
                     "YOU ESCAPED!",
                     0.2f, 0.8f, 0.2f);

    drawCenteredTextX(200, 400, 270,
                     "Thank you for playing",
                     0.6f, 0.8f, 1.0f);
}



// =============================================================================
// GAME LOGIC: COLLISIONS & INPUT
// =============================================================================

// check collisions with enemies/goals
void checkCollisions() {
    
    if (currentScene == 1) {
        // Hit Bug
        if (playerX > 350 && playerX < 450 && playerY > 200 && playerY < 300) {
            playSound("assets/lose.wav");
            popupStatus = 1;}
        // Reach Punch Card
        if (playerX > 680 && playerY < 150){
            playSound("assets/success.wav");
            popupStatus = 2;}
    }
    else if (currentScene == 2) {
            // Hit Virus (New Raised Coordinates)
            if (playerX > 380 && playerX < 480 && playerY > 330 && playerY < 430) {
                playSound("assets/lose.wav");
                popupStatus = 1;
            }
            // Reach Cloud (New Rectangle Coordinates)
            if (playerX > 680 && playerX < 780 && playerY > 350 && playerY < 470) {
                playSound("assets/success.wav");
                popupStatus = 2;
            }
        }
    else if (currentScene == 3) {
            // Door A (Wrong)
            if (playerX > 180 && playerX < 280 && playerY > 230 && playerY < 370) {
                playSound("assets/lose.wav");
                popupStatus = 1; // System Failure!
            }
            // Door B (Wrong)
            if (playerX > 380 && playerX < 480 && playerY > 230 && playerY < 370) {
                playSound("assets/lose.wav");
                popupStatus = 1; // System Failure!
            }
            // Door C (Correct - Neural Networks!)
            if (playerX > 580 && playerX < 680 && playerY > 230 && playerY < 370) {
                playSound("assets/success.wav");
                popupStatus = 2; // Mission Success!
            }
        }
            
        }

        
        
        // Special Keys (Arrows) for player movement
        void specialKeys(int key, int x, int y) {
            if (popupStatus != 0) return;
            if (currentScene > 0 && currentScene < 4) {
                if (key == GLUT_KEY_UP) playerY += 15.0f;
                if (key == GLUT_KEY_DOWN) playerY -= 15.0f;
                if (key == GLUT_KEY_LEFT) playerX -= 15.0f;
                if (key == GLUT_KEY_RIGHT) playerX += 15.0f;
                checkCollisions();
            }
            glutPostRedisplay();
        }
        
        
        
        // Normal Keys (Enter) for scene transitions *
        void keyboard(unsigned char key, int x, int y) {
            if (popupStatus != 0) {
                if (key == 13) { // Enter key
                    if (popupStatus == 2) currentScene++;
                    if(currentScene == 4){
                        playSound("assets/win.wav");
                    }
                    playerX = 50.0f; playerY = 50.0f;
                    popupStatus = 0;
                    glutPostRedisplay();
                }
                return;
            }
            if (currentScene == 0 && key == 13) {
                currentScene = 1;
                playerX = 50.0f; playerY = 50.0f;
                glutPostRedisplay();
            }
        }
        

// =============================================================================
// DISPLAY
// =============================================================================
        
        void display() {
            playSceneSound();
            
            glClear(GL_COLOR_BUFFER_BIT);
            
            switch(currentScene) {
                    
                case 0: drawIntro(); break;
                case 1: drawPast(); break;
                case 2: drawPresent(); break;
                case 3: drawFuture(); break;
                case 4: drawEnd(); break;
            }
            
            // popup messages
            if (popupStatus == 1) {
                MySquare(200, 250, 400, 100, 0.8f, 0.2f, 0.2f);
                drawCenteredTextX(200, 400, 295,
                                 "SYSTEM FAILURE! Press ENTER to Retry.",
                                 1.0f, 1.0f, 1.0f);
            } else if (popupStatus == 2) {
                MySquare(200, 250, 400, 100, 0.2f, 0.8f, 0.2f);
                drawCenteredTextX(200, 400, 295,
                                 "MISSION SUCCESS! Press ENTER to Advance.",
                                 0.0f, 0.0f, 0.0f);
            }
            glFlush();
        }

        // setup projection
        void init() {
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            // 2D viewing/projection through orthographic viewing
            gluOrtho2D(0.0, 800.0, 0.0, 600.0); // Set coordinate system
            glMatrixMode(GL_MODELVIEW);
        }
        
// =============================================================================
// MAIN
// =============================================================================

int main(int argc, char** argv) {
            glutInit(&argc, argv);
            glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
            glutInitWindowSize(800, 600);
            glutInitWindowPosition(300, 150);
            glutCreateWindow("Time-Switch Escape City");
            
            init();
            loadMyTextures();
            
            glutDisplayFunc(display);
            glutKeyboardFunc(keyboard);
            glutSpecialFunc(specialKeys);
            glutMainLoop();
            return 0;
        }


/* ====================================================
   REFERENCES
   ====================================================

1. OpenGL & GLUT Documentation:
https://www.opengl.org/documentation/

2. Sound playback uses the macOS afplay command.

3. Some sound effects were obtained from Pixabay:
https://pixabay.com/sound-effects/

4. Some visual inspiration/background assets were
   obtained from online sources such as Pinterest

====================================================
*/
