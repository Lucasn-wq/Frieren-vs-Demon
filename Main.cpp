#include "raylib.h"
#include <string>

// ---------------------------------------------------
// Fighter data
// ---------------------------------------------------
struct Fighter {
    std::string name;
    int maxHP;
    int hp;
    int attackDamage;
    int specialDamage;
    int healAmount;
};

enum GameState {
    STATE_TITLE,
    STATE_BATTLE,
    STATE_WIN,
    STATE_LOSE
};

// ---------------------------------------------------
// Reset battle values
// ---------------------------------------------------
void ResetBattle(Fighter& player, Fighter& enemy, bool& playerTurn, GameState& state,
                 std::string& msg1, std::string& msg2)
{
    player.name = "Frieren";
    player.maxHP = 100;
    player.hp = player.maxHP;
    player.attackDamage = 18;
    player.specialDamage = 30;
    player.healAmount = 20;

    enemy.name = "Demon Knight";
    enemy.maxHP = 120;
    enemy.hp = enemy.maxHP;
    enemy.attackDamage = 15;
    enemy.specialDamage = 25;
    enemy.healAmount = 18;

    msg1 = "A fearsome " + enemy.name + " appears!";
    msg2 = "Your turn - choose a move (1-3).";

    playerTurn = true;
    state = STATE_BATTLE;
}

// ---------------------------------------------------
// Simple HP bar
// ---------------------------------------------------
void DrawHPBar(int x, int y, int w, int h, int hp, int maxHP) {
    DrawRectangle(x, y, w, h, DARKGRAY);

    float ratio = (float)hp / (float)maxHP;
    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;

    int fillWidth = (int)(w * ratio);
    DrawRectangle(x, y, fillWidth, h, GREEN);
}

// ---------------------------------------------------
// MAIN
// ---------------------------------------------------
int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Frieren vs Demon - Turn-Based Battle");
    SetTargetFPS(60);

    // ------------------------------------
    // Load background
    // ------------------------------------
    Texture2D backgroundTex = LoadTexture("2dm castle bosss.png");

    // ------------------------------------
    // Load Frieren and remove green background
    // ------------------------------------
    Image frierenImg = LoadImage("frieren design.png");
    // Green background shades
    ImageColorReplace(&frierenImg, (Color){16, 104, 26, 255}, BLANK);
    ImageColorReplace(&frierenImg, (Color){19, 105, 23, 255}, BLANK);
    ImageColorReplace(&frierenImg, (Color){28, 95, 29, 255}, BLANK);
    Texture2D frierenTex = LoadTextureFromImage(frierenImg);
    UnloadImage(frierenImg);

    // ------------------------------------
    // Load Demon and remove white background
    // ------------------------------------
    Image demonImg = LoadImage("demon design.png");
    ImageColorReplace(&demonImg, WHITE, BLANK);
    ImageColorReplace(&demonImg, (Color){254, 254, 254, 255}, BLANK);
    Texture2D demonTex = LoadTextureFromImage(demonImg);
    UnloadImage(demonImg);

    // ------------------------------------
    // Background scale
    // ------------------------------------
    float bgScaleX = (float)screenWidth / (float)backgroundTex.width;
    float bgScaleY = (float)screenHeight / (float)backgroundTex.height;
    float bgScale = bgScaleX;
    if (bgScaleY < bgScale) bgScale = bgScaleY;

    // ------------------------------------
    // Frieren idle frames
    // ------------------------------------
    const int FRIEREN_IDLE_FRAMES = 4;
    Rectangle frierenIdleSrc[FRIEREN_IDLE_FRAMES] = {
        {  40, 220, 80, 96 },
        { 120, 220, 80, 96 },
        { 200, 220, 80, 96 },
        { 280, 220, 80, 96 }
    };

    Rectangle frierenDest = { 120.0f, 150.0f, 160.0f, 220.0f };

    // ------------------------------------
    // Demon idle + death frames
    // ------------------------------------
    const int DEMON_TILE = 287;
    const int DEMON_IDLE_FRAMES = 4;

    Rectangle demonIdleSrc[DEMON_IDLE_FRAMES] = {
        { 0.0f,                 0.0f,                 (float)DEMON_TILE, (float)DEMON_TILE },
        { (float)DEMON_TILE,    0.0f,                 (float)DEMON_TILE, (float)DEMON_TILE },
        { 0.0f,                 (float)DEMON_TILE,    (float)DEMON_TILE, (float)DEMON_TILE },
        { (float)DEMON_TILE,    (float)DEMON_TILE,    (float)DEMON_TILE, (float)DEMON_TILE }
    };

    Rectangle demonDeathSrc = {
        (float)(DEMON_TILE * 2),
        (float)(DEMON_TILE * 2),
        (float)DEMON_TILE,
        (float)DEMON_TILE
    };

    Rectangle demonDest = { 520.0f, 120.0f, 150.0f, 150.0f };

    Vector2 origin = { 0.0f, 0.0f };

    // ------------------------------------
    // Animation timers
    // ------------------------------------
    float frierenFrameTime = 0.18f;
    float frierenTimer = 0.0f;
    int   frierenFrame = 0;

    float demonFrameTime = 0.22f;
    float demonTimer = 0.0f;
    int   demonFrame = 0;

    // ------------------------------------
    // Game state
    // ------------------------------------
    Fighter player, enemy;
    GameState state = STATE_TITLE;
    bool playerTurn = true;
    std::string msg1;
    std::string msg2;

    // ------------------------------------
    // Game loop
    // ------------------------------------
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // ================ UPDATE ====================
        if (state == STATE_TITLE) {
            if (IsKeyPressed(KEY_ENTER)) {
                ResetBattle(player, enemy, playerTurn, state, msg1, msg2);
                frierenFrame = demonFrame = 0;
                frierenTimer = demonTimer = 0.0f;
            }
        }
        else if (state == STATE_BATTLE) {
            // Idle animations
            frierenTimer += dt;
            if (frierenTimer >= frierenFrameTime) {   // <- FIXED LINE
                frierenTimer = 0.0f;
                frierenFrame = (frierenFrame + 1) % FRIEREN_IDLE_FRAMES;
            }

            demonTimer += dt;
            if (demonTimer >= demonFrameTime) {
                demonTimer = 0.0f;
                demonFrame = (demonFrame + 1) % DEMON_IDLE_FRAMES;
            }

            if (playerTurn) {
                if (IsKeyPressed(KEY_ONE)) {
                    enemy.hp -= player.attackDamage;
                    msg1 = player.name + " used Attack!";
                    msg2 = enemy.name + " took " + std::to_string(player.attackDamage) + " damage!";
                    playerTurn = false;
                }
                else if (IsKeyPressed(KEY_TWO)) {
                    enemy.hp -= player.specialDamage;
                    msg1 = player.name + " used Special!";
                    msg2 = enemy.name + " took " + std::to_string(player.specialDamage) + " damage!";
                    playerTurn = false;
                }
                else if (IsKeyPressed(KEY_THREE)) {
                    int oldHP = player.hp;
                    player.hp += player.healAmount;
                    if (player.hp > player.maxHP) player.hp = player.maxHP;
                    msg1 = player.name + " used Heal!";
                    msg2 = "Recovered " + std::to_string(player.hp - oldHP) + " HP!";
                    playerTurn = false;
                }

                if (enemy.hp <= 0) {
                    enemy.hp = 0;
                    state = STATE_WIN;
                    msg1 = enemy.name + " was defeated!";
                    msg2 = "Press R to restart.";
                }
            }
            else {
                int move = GetRandomValue(1, 3);
                if (move == 1) {
                    player.hp -= enemy.attackDamage;
                    msg1 = enemy.name + " used Attack!";
                    msg2 = player.name + " took " + std::to_string(enemy.attackDamage) + " damage!";
                }
                else if (move == 2) {
                    player.hp -= enemy.specialDamage;
                    msg1 = enemy.name + " used Special!";
                    msg2 = player.name + " took " + std::to_string(enemy.specialDamage) + " damage!";
                }
                else {
                    int oldHP = enemy.hp;
                    enemy.hp += enemy.healAmount;
                    if (enemy.hp > enemy.maxHP) enemy.hp = enemy.maxHP;
                    msg1 = enemy.name + " used Heal!";
                    msg2 = "Recovered " + std::to_string(enemy.hp - oldHP) + " HP!";
                }

                if (player.hp <= 0) {
                    player.hp = 0;
                    state = STATE_LOSE;
                    msg1 = "Frieren has fallen...";
                    msg2 = "Press R to restart.";
                }

                playerTurn = true;
            }
        }
        else if (state == STATE_WIN || state == STATE_LOSE) {
            frierenTimer += dt;
            if (frierenTimer >= frierenFrameTime) {
                frierenTimer = 0.0f;
                frierenFrame = (frierenFrame + 1) % FRIEREN_IDLE_FRAMES;
            }
            demonTimer += dt;
            if (demonTimer >= demonFrameTime) {
                demonTimer = 0.0f;
                demonFrame = (demonFrame + 1) % DEMON_IDLE_FRAMES;
            }

            if (IsKeyPressed(KEY_R)) {
                ResetBattle(player, enemy, playerTurn, state, msg1, msg2);
                frierenFrame = demonFrame = 0;
                frierenTimer = demonTimer = 0.0f;
            }
        }

        // ================ DRAW ======================
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTextureEx(
            backgroundTex,
            (Vector2){
                (screenWidth - backgroundTex.width * bgScale) / 2.0f,
                (screenHeight - backgroundTex.height * bgScale) / 2.0f
            },
            0.0f,
            bgScale,
            WHITE
        );

        if (state == STATE_TITLE) {
            DrawText("FRIEREN VS DEMON", 180, 80, 32, RAYWHITE);
            DrawText("Press ENTER to start", 220, 140, 24, RAYWHITE);

            DrawText("Controls:", 40, 260, 20, YELLOW);
            DrawText("1 = Attack", 40, 290, 20, YELLOW);
            DrawText("2 = Special", 40, 320, 20, YELLOW);
            DrawText("3 = Heal", 40, 350, 20, YELLOW);
        }
        else {
            Rectangle frierenSrc = frierenIdleSrc[frierenFrame];
            DrawTexturePro(frierenTex, frierenSrc, frierenDest, origin, 0.0f, WHITE);

            Rectangle demonSrc;
            if (state == STATE_WIN) {
                demonSrc = demonDeathSrc;
            } else {
                demonSrc = demonIdleSrc[demonFrame];
            }
            DrawTexturePro(demonTex, demonSrc, demonDest, origin, 0.0f, WHITE);

            DrawText(player.name.c_str(), (int)frierenDest.x, (int)frierenDest.y - 20, 20, RAYWHITE);
            DrawText(enemy.name.c_str(),  (int)demonDest.x,   (int)demonDest.y - 20, 20, RAYWHITE);

            DrawHPBar(40, 360, 260, 18, player.hp, player.maxHP);
            DrawHPBar(500, 40, 260, 18, enemy.hp, enemy.maxHP);

            std::string php = "HP: " + std::to_string(player.hp) + "/" + std::to_string(player.maxHP);
            std::string ehp = "HP: " + std::to_string(enemy.hp)  + "/" + std::to_string(enemy.maxHP);
            DrawText(php.c_str(), 40, 382, 18, RAYWHITE);
            DrawText(ehp.c_str(), 500, 62, 18, RAYWHITE);

            DrawText(msg1.c_str(), 40, 10, 20, RAYWHITE);
            DrawText(msg2.c_str(), 40, 35, 20, RAYWHITE);

            if (state == STATE_BATTLE) {
                DrawText("Your moves: 1-Attack  2-Special  3-Heal", 160, 410, 18, YELLOW);
                if (playerTurn) {
                    DrawText("Your turn", 350, 380, 18, GREEN);
                } else {
                    DrawText("Enemy's turn", 330, 380, 18, RED);
                }
            }
            else if (state == STATE_WIN) {
                DrawText("VICTORY!", 330, 200, 30, GOLD);
                DrawText("Press R to restart", 300, 230, 20, RAYWHITE);
            }
            else if (state == STATE_LOSE) {
                DrawText("DEFEAT...", 330, 200, 30, RED);
                DrawText("Press R to restart", 300, 230, 20, RAYWHITE);
            }
        }

        EndDrawing();
    }

    UnloadTexture(backgroundTex);
    UnloadTexture(frierenTex);
    UnloadTexture(demonTex);
    CloseWindow();
    return 0;
}
