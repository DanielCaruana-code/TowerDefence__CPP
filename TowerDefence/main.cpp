#include "raylib.h"
#include "string"
#include <raymath.h>
#include <vector>

using namespace std;

// Forward declarations of classes 
class Tower;
class Enemy;
class Goblin;
class Skeleton;
class Knight;
class Archer;
class Wizard; 

//Declarations of Sound
Sound Sell;
Sound BackgroundMusic;

// Declarations for the waves system
int currentWave = 0;
int enemiesSpawnedThisWave = 0; 
bool waveActive = false;
float spawnTimer = 0.0f;
const float spawnInterval = 0.5f;
vector<int> waves = {5, 10, 15};
vector<int> enemyHealthPerWave = {3, 4, 7}; 
vector<int> enemySpeedPerWave = {1, 2, 3};  

// Declarations of vectors
vector<Enemy*> enemies;  
vector<Tower*> towers;
vector<int> towerCosts = {150, 200, 250};
vector<Vector2> EnemyWaypoints = {
    {112, 176}, {176, 176}, {176, 336}, {208, 336}, {208, 432}, {370, 432},
    {370, 432}, {370, 468}, {468, 468}, {468, 336}, {336, 336}, {336, 176},
    {432, 176}, {432, 236}, {544, 236}
};

// Enumerations
enum FloorTile {
    Place = 0, Floor = 1, Wall = 2, Door = 3, FKnight = 4, FArcher = 5, FWizard = 6
};

// Declaration of the user variables
float radius = 100.0f;
int currency = 300;
int playerHealth = 10;
int* PlayerHealth = &playerHealth;
int* Currency = &currency;
int SelectedTower = 0;
bool isPlayerDead = false;

string PlaceableTowers[4] = {"None", "Knight", "Archer", "Mage"};

const int rows = 20;
const int cols = 20;
const int tileSize = 32;

// Textures
Texture2D floorTexture, wallTextures, placeTextures, doorTextures;
Texture2D knightTextures, archerTextures, wizardTextures, coinTextures;
Texture2D goblinTextures, skeletonTextures; 

// Game map
int gameMap[rows][cols] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0},
    {0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0},
    {0,0,0,1,1,1,2,2,2,2,1,1,1,1,2,2,2,0,0,0},
    {0,0,0,2,2,1,2,2,2,2,1,2,2,1,2,2,2,0,0,0},
    {0,0,0,2,2,1,2,2,2,2,1,2,2,1,1,1,3,0,0,0},
    {0,0,0,2,2,1,2,2,2,2,1,2,2,2,2,2,2,0,0,0},
    {0,0,0,2,2,1,2,2,2,2,1,2,2,2,2,2,2,0,0,0},
    {0,0,0,2,2,1,1,2,2,2,1,1,1,1,1,2,2,0,0,0},
    {0,0,0,2,2,2,1,2,2,2,2,2,2,2,1,2,2,0,0,0},
    {0,0,0,2,2,2,1,2,2,2,2,2,2,2,1,2,2,0,0,0},
    {0,0,0,2,2,2,1,1,1,1,1,1,2,2,1,2,2,0,0,0},
    {0,0,0,2,2,2,2,2,2,2,2,1,1,1,1,2,2,0,0,0},
    {0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0},
    {0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

// Enemy base class
class Enemy {
protected:
    Vector2 position;
    int speed;
    int currentPoint;
    int health;
    Texture2D texture;
    bool isAlive;
    int bounty;

public:
    Enemy(Vector2 startPos, int moveSpeed, Texture2D texture, int startHealth, int bountyValue)
        : position(startPos), speed(moveSpeed), currentPoint(0), 
          health(startHealth), texture(texture), isAlive(true), bounty(bountyValue) {}

    virtual ~Enemy() = default;

    bool IsAlive() const { return isAlive; }

    void moveTo(Vector2 target, float deltaTime) {
        if (!isAlive) return;
        position = Vector2MoveTowards(position, target, speed * deltaTime * 60.0f);
    }

    virtual void takeDamage(int damageAmount) {
        if (!isAlive) return;
        
        health -= damageAmount;
        if (health <= 0) {
            death();
        }
    }

    virtual void death() {
        isAlive = false;
        *Currency += bounty;
    }

    virtual void followPath(const vector<Vector2>& waypoints, int* playerHealth, float deltaTime) {
    if (currentPoint < static_cast<int>(waypoints.size())) {
        moveTo(waypoints[currentPoint], deltaTime);
        if (Vector2Distance(position, waypoints[currentPoint]) < 5.0f) {
            currentPoint++;
        }
    } else {
        isAlive = false;
        *playerHealth -= 1;
    }
}

    virtual void Draw() const {
        if (isAlive) {
            DrawTexture(texture, position.x - texture.width/2, position.y - texture.height/2, WHITE);
        }
    }

    Vector2 getPosition() const { return position; }
};

// Goblin class
class Goblin : public Enemy {
public:
    Goblin(Vector2 startPos, int moveSpeed, Texture2D texture, int startHealth)
        : Enemy(startPos, moveSpeed, texture, startHealth, 50) {}

};

// Skeleton class
class Skeleton : public Enemy {
public:
    Skeleton(Vector2 startPos, int moveSpeed, Texture2D texture, int startHealth)
        : Enemy(startPos, moveSpeed, texture, startHealth, 75) {}

};


class Tower {
    protected:
        int health, damage;
        float radius, attackSpeed;
        Texture2D texture;
        bool isAttacking, isAlive;
        Vector2 TargetPos, TowerPosition;
        float attackCooldown;
    
    public:
        Tower(int health, int damage, float radius, float attackSpeed, Texture2D texture, bool isAttacking,bool isAlive, Vector2 TowerPosition)
            : health(health), damage(damage), radius(radius), attackSpeed(attackSpeed), 
              texture(texture), isAttacking(false), isAlive(true), TowerPosition(TowerPosition), attackCooldown(0.0f) {}
        
        virtual ~Tower() = default;
    
        void selfDamage() {
            health -= 1;
            if(health <= 0) {
                isAlive = false;  // Marks tower as dead
            }
        }
    

        virtual void Update(float deltaTime) {
            attackCooldown -= deltaTime;
            isAttacking = false;
            
            // Find closest enemy in range
            Enemy* closestEnemy = nullptr;
            float closestDistance = radius;
            
            for (auto& enemy : enemies) {
                if (!enemy->IsAlive()) continue;
                
                float distance = Vector2Distance(TowerPosition, enemy->getPosition());
                if (distance <= radius && distance < closestDistance) {
                    closestDistance = distance;
                    closestEnemy = enemy;
                }
            }
            
            // Attack if found a target and cooldown is ready
            if (closestEnemy && attackCooldown <= 0.0f) {
                isAttacking = true;
                TargetPos = closestEnemy->getPosition();
                closestEnemy->takeDamage(damage);
                attackCooldown = 1.0f / attackSpeed;
                selfDamage();
            }
        }
        
        void Draw(){
        // Draw tower sprite
        DrawTexture(texture, TowerPosition.x - tileSize / 2, TowerPosition.y - tileSize / 2, WHITE);

        //Draw attack range circle
        DrawCircleLinesV(TowerPosition, radius, GRAY);
        

        if (isAttacking)
        {
            DrawLineEx(TowerPosition, TargetPos, 4.0f, RED);
        }

    
    }

    Vector2 getPosition() const { return TowerPosition; }
    float getRadius() const { return radius; }
    bool IsAlive() const { return isAlive; }

};

// Knight class
class Knight : public Tower {
public:
    Knight(int health ,int damage, float radius, float attackSpeed, Texture2D texture,bool isAttacking, Vector2 TowerPosition)
     : Tower(health, damage, 50.0f, attackSpeed, texture, isAttacking, true, TowerPosition) {}

void Update(float deltaTime) override {
    Tower::Update(deltaTime);
}

void Draw() {
    Tower::Draw();
}

    float getRadius() const  { return radius; }
    Vector2 getPosition() const { return TowerPosition; }
};

class Archer : public Tower {
    public:
        Archer(int health ,int damage, float radius, float attackSpeed, Texture2D texture,bool isAttacking, Vector2 TowerPosition)
         : Tower(health, damage, radius, attackSpeed, texture, isAttacking, true, TowerPosition) {}

        void Update(float deltaTime) override {
            Tower::Update(deltaTime);
        }
        void Draw() {
            Tower::Draw();
        }
    
        Vector2 getPosition() const { return TowerPosition; }
        float getRadius() const { return radius; }
    
    };

class Wizard : public Tower {
public:
    Wizard(int health ,int damage, float radius, float attackSpeed, Texture2D texture,bool isAttacking, Vector2 TowerPosition)
     : Tower(health, damage, 150.0f, attackSpeed, texture, isAttacking, true, TowerPosition) {}

    void Update(float deltaTime) override {
        Tower::Update(deltaTime);
    }
    void Draw() { 
        Tower::Draw(); 
    }
 
    Vector2 getPosition() const { return TowerPosition; }
    float getRadius() const { return radius; }

};


// Function declarations
void LoadTextures();
void UnloadTextures();
void DrawUI();
void PlaceTower();
void PlayerDead();
void DrawMap();
void LoadAudio();
void UnloadAudio();

// Wave system functions
void StartNextWave() {
    if (currentWave < static_cast<int>(waves.size())) {
        waveActive = true;
        currentWave++;
    }else 
    {
        currentWave = 1;
        waveActive = true;
    }
}

bool AreAllEnemiesDefeated() { 
    for (const auto& enemy : enemies) {
        if (enemy->IsAlive()) return false;
    }
    return true;
}

void SpawnWave(float deltaTime) {
    if (!waveActive || currentWave == 0) return;
    
    int waveIndex = currentWave - 1;
    int totalEnemies = waves[waveIndex];
    
    spawnTimer += deltaTime;
    
    if (spawnTimer >= spawnInterval && enemiesSpawnedThisWave < totalEnemies) {
        // First wave - only goblins
        if (currentWave == 1) {
            enemies.push_back(new Goblin(
                {112, 176}, 
                enemySpeedPerWave[waveIndex], 
                goblinTextures, 
                enemyHealthPerWave[waveIndex]
            ));
        } 
        // Second and third waves - random between goblin and skeleton
        else {
            if (GetRandomValue(0, 1) == 0) {
                enemies.push_back(new Goblin(
                    {112, 176}, 
                    enemySpeedPerWave[waveIndex], 
                    goblinTextures, 
                    enemyHealthPerWave[waveIndex]
                ));
            } else {
                enemies.push_back(new Skeleton(
                    {112, 176},
                    enemySpeedPerWave[waveIndex] * 0.8f,
                    skeletonTextures,
                    enemyHealthPerWave[waveIndex] * 1.5f
                ));
            }
        }
        
        enemiesSpawnedThisWave++;
        spawnTimer = 0.0f;
    }
}

// Main function
int main() {
    const int screenWidth = 640;
    const int screenHeight = 640;
    float deltaTime = 0.0f;
    InitWindow(screenWidth, screenHeight, "Dungeon-Tower-Defence");
    InitAudioDevice();
    SetTargetFPS(60);
    LoadAudio();
    LoadTextures();
    PlaySound(BackgroundMusic);

    while (!WindowShouldClose()) {
        deltaTime = GetFrameTime();
        
        // Wave logic
        if (waveActive) {
            SpawnWave(deltaTime);
            if (enemiesSpawnedThisWave >= waves[currentWave-1] && AreAllEnemiesDefeated()) {
                waveActive = false;
            }
        } else {
            if (AreAllEnemiesDefeated()) {
                StartNextWave();
                enemiesSpawnedThisWave = 0;
                spawnTimer = 0.0f;
            }
        }


        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawMap();
        DrawUI();
        PlayerDead();
        PlaceTower();

        // Updates all enemies
        for (auto& enemy : enemies) {
            enemy->Draw();
            enemy->followPath(EnemyWaypoints, PlayerHealth, deltaTime);
        }

        // Updates all towers
        for (auto& tower : towers) {
            tower->Draw();
            tower->Update(deltaTime);
        }

        // Cleans up dead towers
        for (auto it = towers.begin(); it != towers.end(); ) {
            if (!(*it)->IsAlive()) {
                Vector2 pos = (*it)->getPosition();
                int col = pos.x / tileSize;
                int row = pos.y / tileSize;
                
                if (row >= 0 && row < rows && col >= 0 && col < cols) {
                    gameMap[row][col] = Wall;
                }
                
                delete *it;
                it = towers.erase(it);
            } else {
                ++it;
            }
        }
        
        // Clean up dead enemies
        for (auto it = enemies.begin(); it != enemies.end(); ) {
            if (!(*it)->IsAlive()) {
                delete *it;
                it = enemies.erase(it);
            } else {
                ++it;
            }
        }

        EndDrawing();
    }
    
    // Cleanup
    for (auto& enemy : enemies) delete enemy;
    for (auto& tower : towers) delete tower;
    
    UnloadTextures();
    UnloadAudio();
    CloseAudioDevice();
    CloseWindow();
    return 0;
} 

// Function definitions
void LoadTextures() {
    floorTexture = LoadTexture("Images/tile_path.png");
    wallTextures = LoadTexture("Images/tile_Wall.png");
    placeTextures = LoadTexture("Images/Dungeon_Tileset.png");
    doorTextures = LoadTexture("Images/Dungeon_Door.png");
    knightTextures = LoadTexture("Images/Knight.png");
    archerTextures = LoadTexture("Images/Archer.png");
    wizardTextures = LoadTexture("Images/Wizard.png");
    coinTextures = LoadTexture("Images/Coin.png");
    goblinTextures = LoadTexture("images/Goblin.png");
    skeletonTextures = LoadTexture("images/Skeleton.png");
}

void UnloadTextures() {
    UnloadTexture(floorTexture);
    UnloadTexture(wallTextures);
    UnloadTexture(placeTextures);
    UnloadTexture(doorTextures);
    UnloadTexture(knightTextures);
    UnloadTexture(archerTextures);
    UnloadTexture(wizardTextures);
    UnloadTexture(coinTextures);
    UnloadTexture(goblinTextures);
    UnloadTexture(skeletonTextures);
}



void DrawUI() {
    
    Vector2 MousePosition = GetMousePosition();

    DrawText(TextFormat("Selected tower: %s", PlaceableTowers[SelectedTower].c_str()), 1, 1, 24, BLACK);

    Rectangle knightButton = {560, 128, 96, 76};
    Rectangle archerButton = {560, 250, 96, 76};
    Rectangle wizardButton = {560, 370, 96, 76};
    Rectangle ExitButton = {480, 590, 160, 50};
    Rectangle SellButton = {160, 590, 160, 50};


    DrawRectangleRec(SellButton, GRAY);
    DrawText("<Sell>", SellButton.x, SellButton.y, 26, BLACK);

    DrawRectangleRec(ExitButton, GRAY);
    DrawText("<Exit>", ExitButton.x, ExitButton.y, 26, BLACK);

    DrawRectangleRec(knightButton, GRAY);
    DrawTexture(knightTextures, knightButton.x + 25, knightButton.y + 8, WHITE);
    DrawTexture(coinTextures, knightButton.x + 2, knightButton.y + 48, WHITE);
    DrawText("150", knightButton.x + 30, knightButton.y + 48, 26, BLACK);

    DrawRectangleRec(archerButton, GRAY);
    DrawTexture(archerTextures, archerButton.x + 25, archerButton.y + 8, WHITE);
    DrawTexture(coinTextures, archerButton.x + 2, archerButton.y + 48, WHITE);
    DrawText("200", archerButton.x + 30, archerButton.y + 48, 26, BLACK);

    DrawRectangleRec(wizardButton, GRAY);
    DrawTexture(wizardTextures, wizardButton.x + 25, wizardButton.y + 8, WHITE);
    DrawTexture(coinTextures, wizardButton.x + 2, wizardButton.y + 48, WHITE);
    DrawText("250", wizardButton.x + 30, wizardButton.y + 48, 26, BLACK);

    DrawRectangle(320, 1, 160, 64, GRAY);
    DrawTexture(coinTextures, 320, 6, WHITE);
    DrawText(TextFormat("Score: %d", *Currency), 345, 11, 20, BLACK);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(MousePosition, knightButton)) SelectedTower = 1;
        else if (CheckCollisionPointRec(MousePosition, archerButton)) SelectedTower = 2;
        else if (CheckCollisionPointRec(MousePosition, wizardButton)) SelectedTower = 3;
        else if (CheckCollisionPointRec(MousePosition, ExitButton)) {
            CloseWindow();
        }
        else if (CheckCollisionPointRec(MousePosition, SellButton)) {
            PlaySound(Sell);  // Play the sell sound
            for (int row = 0; row < rows; ++row) {
                for (int col = 0; col < cols; ++col) {
                    
                    if (gameMap[row][col] == FKnight) {
                        gameMap[row][col] = Wall;
                        currency += towerCosts[0];  
                   }
                    else if(gameMap[row][col] == FArcher) {
                        gameMap[row][col] = Wall;
                        currency += towerCosts[1];
                    }
                    else if(gameMap[row][col] == FWizard) {
                        gameMap[row][col] = Wall;
                        currency += towerCosts[2];
                    }
                }
            }
            towers.clear();  // Clear the vector of towers
        }
    }


    if (isPlayerDead == true) {
        DrawText("Game Over", 150, 300, 60, RED);
    }

}

void PlaceTower() {

    Vector2 MousePosition = GetMousePosition();
    int row = MousePosition.y / tileSize;
    int col = MousePosition.x / tileSize;
    Vector2 TowerPosition = {static_cast<float>(col * tileSize + tileSize / 2),
                             static_cast<float>(row * tileSize + tileSize / 2)};

    if (row >= 0 && row < rows && col >= 0 && col < cols && gameMap[row][col] == Wall) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (SelectedTower == 1 && currency >= towerCosts[0]) {
                gameMap[row][col] = FKnight;
                towers.push_back(new Knight(10, 3, radius, 1.0f, knightTextures, false, TowerPosition));
                currency -= towerCosts[0];

            } else if (SelectedTower == 2 && currency >= towerCosts[1]) {
                gameMap[row][col] = FArcher;
                towers.push_back(new Archer(6, 5, radius, 1.0f, archerTextures, false, TowerPosition));
                currency -= towerCosts[1];


            } else if (SelectedTower == 3 && currency >= towerCosts[2]) {
                gameMap[row][col] = FWizard;
                towers.push_back(new Wizard(3, 7, radius, 1.0f, wizardTextures, false, TowerPosition));
                currency -= towerCosts[2];
            }
        }
    }
}

void LoadAudio() {
    // Load sound effects
    Sell = LoadSound("Sound/Money.wav");
    BackgroundMusic = LoadSound("Sound/Music.mp3");
    SetSoundVolume(Sell, 0.5f); // Set volume for the sound
    SetSoundVolume(BackgroundMusic, 0.5f);// Set volume for the music
}

void UnloadAudio() {
    // Unload sound effects
    UnloadSound(Sell);
    UnloadSound(BackgroundMusic);
}
void PlayerDead() {
    if(*PlayerHealth <= 0) {
        waveActive = false;
        isPlayerDead = true;
        enemies.clear();
        towers.clear();  // Clear the vector of towers
    }
}

void DrawMap() {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            int posX = col * tileSize;
            int posY = row * tileSize;

            DrawTexture(wallTextures, posX, posY, WHITE);

            switch (gameMap[row][col]) {
                case Floor: DrawTexture(floorTexture, posX, posY, WHITE); break;
                case Place: DrawTexture(placeTextures, posX, posY, WHITE); break;
                case Door: DrawTexture(doorTextures, posX, posY, WHITE); break;
                case FKnight: DrawTexture(knightTextures, posX, posY, WHITE); break;
                case FArcher: DrawTexture(archerTextures, posX, posY, WHITE); break;
                case FWizard: DrawTexture(wizardTextures, posX, posY, WHITE); break;
            
            }

        }
    }

}