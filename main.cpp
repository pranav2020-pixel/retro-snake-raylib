#include <iostream>
#include <raylib.h>
#include <deque> //to use deque
#include <raymath.h>

using namespace std;
// press f5 to run the program

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};
Color softBlue = {173, 216, 230, 255}; // light pastel blue

int cellsize = 30;
int cellcount = 25;
int offset = 75;

double lastUpdateTime = 0;

bool ElementInDeque(Vector2 element, deque<Vector2> deque)
{
    for (unsigned int i = 0; i < deque.size(); i++)
    {
        if (Vector2Equals(deque[i], element))
        {
            return true;
        }
    }
    return false;
}
bool eventTriggered(double interval)
{
    double CurrentTime = GetTime();
    if (CurrentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = CurrentTime;
        return true;
    }
    return false;
}

class Snake
{
public:
    deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    Vector2 direction = {1, 0};
    bool addSegment = false;
    Texture2D headTexture;
    Texture2D bodyTexture;

    Snake()
    {
        Image headImg = LoadImage("graphics/snake_head.png");
        ImageResize(&headImg, cellsize, cellsize); // fit to grid cell
        headTexture = LoadTextureFromImage(headImg);
        UnloadImage(headImg);

        Image bodyImg = LoadImage("graphics/snake_body_segment.png"); // your PNG file
        ImageResize(&bodyImg, cellsize, cellsize);                    // ensures it fits the grid cell
        bodyTexture = LoadTextureFromImage(bodyImg);
        UnloadImage(bodyImg);
    }

    ~Snake()
    {
        UnloadTexture(headTexture);
        UnloadTexture(bodyTexture);
    }

    void Draw() {
    // Draw head with texture
    Vector2 head = body[0];
    DrawTexture(headTexture,
                offset + head.x * cellsize,
                offset + head.y * cellsize,
                WHITE);

    // Draw body segments with texture
    for (unsigned int i = 1; i < body.size(); i++) {
        float x = body[i].x;
        float y = body[i].y;

        DrawTexture(bodyTexture,
                    offset + x * cellsize,
                    offset + y * cellsize,
                    WHITE);
    }
}

    void update()
    {
        body.push_front(Vector2Add(body[0], direction));
        if (!addSegment)
            body.pop_back();
        else
            addSegment = false;
    }

    void Reset()
    {
        body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        direction = {1, 0};
    }
};

class food
{

public:
    Vector2 position;
    Texture2D texture;
    food(deque<Vector2> snakeBody)
    {
        Image image = LoadImage("graphics/egg.png");
        ImageResize(&image, cellsize, cellsize); // shrink to fit cell
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        position = GenerateRandomPos(snakeBody);
    }
    ~food()
    {
        UnloadTexture(texture);
    }
    void draw()
    {
        DrawTexture(texture, offset + position.x * cellsize, offset + position.y * cellsize, WHITE);
    }

    Vector2 GenerateRandomCell()
    {
        float x = GetRandomValue(0, cellcount - 1);
        float y = GetRandomValue(0, cellcount - 1);
        return Vector2{x, y};
    }
    Vector2 GenerateRandomPos(deque<Vector2> snakeBody)
    {
        float x = GetRandomValue(0, cellcount - 1);
        float y = GetRandomValue(0, cellcount - 1);
        Vector2 position = {x, y};
        while (ElementInDeque(position, snakeBody))
        {
            position = GenerateRandomCell();
        }
        return position;
    }
};

class Game
{
public:
    Snake snake = Snake();
    food Food = food(snake.body);
    bool running = true;
    bool gameOver = false;
    int score = 0;
    Sound eatSound;
    Sound wallSound;

    Game()
    {
        InitAudioDevice();
        eatSound = LoadSound("Sounds/eatbite.mp3");
        wallSound = LoadSound("Sounds/aaa.mp3");
    }

    ~Game()
    {
        UnloadSound(eatSound);
        UnloadSound(wallSound);
        CloseAudioDevice();
    }

    void Draw()
    {
        snake.Draw();
        Food.draw();
    }
    void update()
    {
        if (running)
        {
            snake.update();
            Checkcollisionwithfood();
            Checkcollisionwithedges();
            checkCollisionwithTail();
        }
    }
    void Checkcollisionwithfood()
    {
        if (Vector2Equals(snake.body[0], Food.position))
        {
            Food.position = Food.GenerateRandomPos(snake.body);
            snake.addSegment = true;
            score++;
            PlaySound(eatSound);
        }
    }
    void Checkcollisionwithedges()
    {
        if (snake.body[0].x == cellcount || snake.body[0].x == -1)
        {
            GameOver();
        }
        if (snake.body[0].y == cellcount || snake.body[0].y == -1)
        {
            GameOver();
        }
    }
    void checkCollisionwithTail()
    {
        deque<Vector2> headlessBody = snake.body;
        headlessBody.pop_front();
        if (ElementInDeque(snake.body[0], headlessBody))
        {
            GameOver();
        }
    }
    void GameOver()
    {
        snake.Reset();
        Food.position = Food.GenerateRandomPos(snake.body);
        running = false;
        score = 0;
        gameOver = true;
        PlaySound(wallSound);
    }
};
int main()
{
    cout << " Starting the game ....." << endl;
    InitWindow(2 * offset + cellsize * cellcount, 2 * offset + cellsize * cellcount, "Retro Snake");
    SetTargetFPS(60);
    Game game = Game();

    while (WindowShouldClose() == false)
    {
        BeginDrawing();
        if (eventTriggered(0.2))
        {
            game.update();
        }
        if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1)
        {
            game.snake.direction = {0, -1};
            game.running = true;
        }
        if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
        {
            game.snake.direction = {0, 1};
            game.running = true;
        }
        if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
        {
            game.snake.direction = {-1, 0};
            game.running = true;
        }
        if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
        {
            game.snake.direction = {1, 0};
            game.running = true;
        }
        if (IsKeyPressed(KEY_SPACE))
        {
            game.running = !game.running; // toggle pause/resume
        }
        ClearBackground(softBlue);
        const char *title = "RETRO SNAKE";
        int titleSize = 50;
        int titleWidth = MeasureText(title, titleSize);
        // Glow background
        DrawRectangle(GetScreenWidth() / 2 - titleWidth / 2 - 10,
                      5,
                      titleWidth + 20,
                      titleSize + 10,
                      Fade(darkGreen, 0.2f));

        DrawText(title,
                 GetScreenWidth() / 2 - titleWidth / 2,
                 10,
                 titleSize,
                 darkGreen);
        DrawRectangleLinesEx(Rectangle{(float)offset - 5, (float)offset - 5, (float)cellsize * cellcount + 10, (float)cellsize * cellcount + 10}, 5, darkGreen);

        const char *controlsMsg = "Arrow Keys = Move | SPACE = Pause";
        int controlsSize = 25;
        int controlsWidth = MeasureText(controlsMsg, controlsSize);

        DrawText(controlsMsg,
                 GetScreenWidth() / 2 - controlsWidth / 2,
                 GetScreenHeight() - 35, // safely inside window
                 controlsSize,
                 darkGreen);

        // Score in top-right corner, outside playfield
        const char *scoreMsg = TextFormat("Score: %i", game.score);
        int scoreSize = 40;
        int scoreWidth = MeasureText(scoreMsg, scoreSize);

        DrawRectangle(GetScreenWidth() - scoreWidth - 40, 20, // 20px from top
                      scoreWidth + 20, 50,
                      Fade(darkGreen, 0.5f));

        DrawText(scoreMsg,
                 GetScreenWidth() - scoreWidth - 30, 30, // inside box
                 scoreSize,
                 WHITE);
        game.Draw();
        if (!game.running)
        {
            if (game.gameOver)
            {
                // Game Over overlay
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, 0.5f));

                const char *gameOverMsg = "GAME OVER";
                int fontSize = 70;
                int textWidth = MeasureText(gameOverMsg, fontSize);
                DrawText(gameOverMsg,
                         GetScreenWidth() / 2 - textWidth / 2,
                         GetScreenHeight() / 2 - fontSize,
                         fontSize,
                         WHITE);

                // Blinking restart text
                if (((int)(GetTime() * 2)) % 2 == 0)
                {
                    const char *restartMsg = "Press ENTER to Restart";
                    int restartSize = 30;
                    int restartWidth = MeasureText(restartMsg, restartSize);
                    DrawText(restartMsg,
                             GetScreenWidth() / 2 - restartWidth / 2,
                             GetScreenHeight() / 2 + 20,
                             restartSize,
                             darkGreen);
                }

                // Restart logic
                if (IsKeyPressed(KEY_ENTER))
                {
                    game.snake.Reset();
                    game.Food.position = game.Food.GenerateRandomPos(game.snake.body);
                    game.running = true;
                    game.gameOver = false;
                }
            }
            else
            {
                // Pause overlay
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.4f));

                const char *pauseMsg = "GAME PAUSED";
                int fontSize = 60;
                int textWidth = MeasureText(pauseMsg, fontSize);
                DrawText(pauseMsg,
                         GetScreenWidth() / 2 - textWidth / 2,
                         GetScreenHeight() / 2 - fontSize,
                         fontSize,
                         WHITE);

                // Blinking resume text
                if (((int)(GetTime() * 2)) % 2 == 0)
                {
                    const char *resumeMsg = "Press SPACE to Resume";
                    int resumeSize = 30;
                    int resumeWidth = MeasureText(resumeMsg, resumeSize);
                    DrawText(resumeMsg,
                             GetScreenWidth() / 2 - resumeWidth / 2,
                             GetScreenHeight() / 2 + 20,
                             resumeSize,
                             darkGreen);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}