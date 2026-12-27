#include "task1_setup.h"
#include "task2_gameplay.h"
#include "task3_leaderboard_drawing.h"

// -------- display callback --------
void GameDisplay() {
    glClearColor(0.36, 0.69, 0.90, 1.0);   // sky blue cartoon background
    glClear(GL_COLOR_BUFFER_BIT);

    if (state == MENU) {
        // white card in the middle
        DrawRoundRect(230, 160, 560, 660, colors[WHITE], 24);
        DrawRoundRect(300, 660, 420, 90, colors[GOLD], 18);
        DrawString(392, 694, "RUSH HOUR", colors[BLACK]);
        DrawString(340, 606, "Save Jerry from Tom!", colors[SADDLE_BROWN]);
        DrawString(430, 530, "1. Start Game", colors[ROYAL_BLUE]);
        DrawString(430, 480, "2. Leader Board", colors[ROYAL_BLUE]);
        DrawString(430, 430, "3. Exit", colors[ROYAL_BLUE]);
        // cartoon mascots
        drawTom(330, 300);
        drawJerry(700, 310);
        DrawString(360, 204, "Press 1, 2 or 3", colors[LIGHT_GRAY]);
    } else if (state == BOARDVIEW) {
        DrawRoundRect(200, 120, 620, 700, colors[WHITE], 24);
        DrawRoundRect(330, 700, 360, 80, colors[GOLD], 16);
        DrawString(388, 726, "LEADER BOARD", colors[BLACK]);
        if (hsCount == 0) {
            DrawString(350, 560, "No scores yet", colors[SADDLE_BROWN]);
        } else {
            int y = 620;
            for (int i = 0; i < hsCount; i++) {
                DrawString(340, y, Num2Str(i + 1) + ". " + hsNames[i] + " - " + Num2Str(hsScores[i]), colors[ROYAL_BLUE]);
                y -= 55;
            }
        }
        DrawString(330, 180, "Press Enter to go back", colors[LIGHT_GRAY]);
    } else if (state == COLOR) {
        DrawRoundRect(230, 170, 560, 640, colors[WHITE], 24);
        DrawRoundRect(330, 680, 360, 80, colors[GOLD], 16);
        DrawString(366, 706, "PICK YOUR TAXI", colors[BLACK]);
        DrawRoundRect(360, 560, 260, 44, colors[YELLOW], 10);
        DrawString(400, 572, "Y = Yellow (fast)", colors[BLACK]);
        DrawRoundRect(360, 490, 260, 44, colors[RED], 10);
        DrawString(400, 502, "R = Red (slow)", colors[WHITE]);
        DrawRoundRect(360, 420, 260, 44, colors[STEEL_BLUE], 10);
        DrawString(400, 432, "A = Random", colors[WHITE]);
        DrawString(300, 330, "Yellow is faster but loses more", colors[SADDLE_BROWN]);
        DrawString(300, 296, "points when it hits Tom.", colors[SADDLE_BROWN]);
    } else if (state == NAME) {
        DrawRoundRect(230, 170, 560, 640, colors[WHITE], 24);
        DrawRoundRect(310, 680, 400, 80, colors[GOLD], 16);
        DrawString(346, 706, "ENTER YOUR NAME", colors[BLACK]);
        DrawRoundRect(310, 520, 400, 60, colors[ROYAL_BLUE], 12);
        DrawString(330, 540, playerName + "_", colors[WHITE]);
        DrawString(310, 420, "Type name, then press Enter", colors[SADDLE_BROWN]);
        DrawString(310, 380, "Max 14 characters", colors[SADDLE_BROWN]);
        drawJerry(740, 280);
    } else if (state == PLAY) {
        drawBoard();
        // Jerry waiting on the board
        for (int i = 0; i < MAXPASS; i++) {
            if (pass[i].active && pass[i].waiting) {
                drawPassenger(pass[i].r, pass[i].c);
            }
        }
        // other cars
        for (int i = 0; i < carCount; i++) {
            drawCar(&cars[i]);
        }
        drawTaxi();
        drawHUD();
    } else if (state == OVER) {
        DrawRoundRect(200, 130, 620, 680, colors[WHITE], 24);
        DrawRoundRect(330, 680, 360, 80, colors[GOLD], 16);
        DrawString(380, 706, "GAME OVER", colors[BLACK]);
        DrawString(330, 610, "Name: " + playerName, colors[ROYAL_BLUE]);
        DrawString(330, 560, "Final Score: " + Num2Str(score), colors[ROYAL_BLUE]);
        DrawString(330, 510, "Jerry saved: " + Num2Str(dropped), colors[ROYAL_BLUE]);
        if (score >= 100) DrawRoundRect(380, 380, 260, 60, colors[LIME_GREEN], 14);
        else DrawRoundRect(340, 380, 340, 60, colors[HOT_PINK], 14);
        if (score >= 100) DrawString(430, 400, "YOU WIN!", colors[BLACK]);
        else DrawString(380, 400, "YOU LOSE, need 100", colors[WHITE]);
        drawTom(260, 250);
        drawJerry(750, 250);
        DrawString(340, 180, "Press Enter for menu", colors[LIGHT_GRAY]);
    }

    glutSwapBuffers();
}

// -------- keyboard input --------
void NonPrintableKeys(int key, int x, int y) {
    if (state == PLAY) {
        if (key == GLUT_KEY_LEFT) { pendingR = 0; pendingC = -1; }
        else if (key == GLUT_KEY_RIGHT) { pendingR = 0; pendingC = 1; }
        else if (key == GLUT_KEY_UP) { pendingR = -1; pendingC = 0; }
        else if (key == GLUT_KEY_DOWN) { pendingR = 1; pendingC = 0; }
    }
    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y) {
    if (key == KEY_ESC) {
        if (state == MENU) {
            cleanup();
            exit(0);
        } else if (state == PLAY) {
            state = MENU;
            return;
        }
    }

    if (state == MENU) {
        if (key == '1') {
            state = COLOR;
        } else if (key == '2') {
            loadLeaderboard();
            state = BOARDVIEW;
        } else if (key == '3') {
            cleanup();
            exit(0);
        }
    } else if (state == BOARDVIEW) {
        if (key == 13 || key == 10) {
            state = MENU;
        }
    } else if (state == COLOR) {
        if (key == 'y' || key == 'Y') {
            taxiColor = 1;
            playerName = "";
            state = NAME;
        } else if (key == 'r' || key == 'R') {
            taxiColor = 0;
            playerName = "";
            state = NAME;
        } else if (key == 'a' || key == 'A') {
            taxiColor = rand() % 2;
            playerName = "";
            state = NAME;
        }
    } else if (state == NAME) {
        if (key == 13 || key == 10) {
            if (playerName.size() == 0) playerName = "Player";
            initGame();
            state = PLAY;
        } else if (key == 8) {
            // backspace
            if (playerName.size() > 0)
                playerName = playerName.substr(0, playerName.size() - 1);
        } else if (key >= 32 && key < 127) {
            if (playerName.size() < 14)
                playerName += (char)key;
        }
    } else if (state == PLAY) {
        if (key == ' ') {
            if (carriedIndex == -1) {
                pickupPassenger();
            } else {
                dropPassenger();
            }
        } else if (key == 'a' || key == 'A') {
            autoMode = !autoMode;
            autoWait = 0;
            cout << "auto mode = " << autoMode << endl;
        }
    } else if (state == OVER) {
        if (key == 13 || key == 10) {
            state = MENU;
        }
    }

    glutPostRedisplay();
}

// -------- timer --------
void Timer(int unused) {
    tick++;

    if (state == PLAY) {
        timeLeft--;
        if (overtakeCool > 0) overtakeCool--;

        // move other cars
        moveCars();

        // move taxi
        if (tick - lastTaxiTick >= taxiDelay) {
            if (autoMode) {
                if (carriedIndex == -1) {
                    // auto pickup
                    bool picked = false;
                    int dr[4] = {-1, 1, 0, 0};
                    int dc[4] = {0, 0, -1, 1};
                    for (int d = 0; d < 4; d++) {
                        if (waitingPassengerAt(taxiR + dr[d], taxiC + dc[d]) != -1) {
                            pickupPassenger();
                            picked = true;
                            break;
                        }
                    }
                    if (!picked) {
                        int sr = 0, sc = 0;
                        if (findAutoStep(sr, sc)) {
                            tryMovePlayer(sr, sc);
                        }
                    }
                } else {
                    if (taxiR == pass[carriedIndex].dr && taxiC == pass[carriedIndex].dc) {
                        dropPassenger();
                    } else {
                        int sr = 0, sc = 0;
                        if (findAutoStep(sr, sc)) {
                            tryMovePlayer(sr, sc);
                        }
                    }
                }
            } else {
                if (pendingR != 0 || pendingC != 0) {
                    tryMovePlayer(pendingR, pendingC);
                    pendingR = 0;
                    pendingC = 0;
                }
            }
        }

        if (timeLeft <= 0) {
            endGame();
        }
    }

    glutTimerFunc(50, Timer, 0);
    glutPostRedisplay();
}

// -------- unused mouse callbacks (kept from starter) --------
void MouseMoved(int x, int y) {
    glutPostRedisplay();
}

void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseClicked(int button, int state, int x, int y) {
    glutPostRedisplay();
}

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char* argv[]) {
    int windowWidth = 1020;
    int windowHeight = 840;

    InitRandomizer();
    loadLeaderboard();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Rush Hour - CS07");
    SetCanvasSize(windowWidth, windowHeight);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutTimerFunc(50, Timer, 0);

    glutMainLoop();
    return 0;
}
