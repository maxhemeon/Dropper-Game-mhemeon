#include "engine.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

#include "shapes/heart.h"
#include "font/fontRenderer.h"

enum state {start, play, over}; //added states from confetti button
state screen;

using namespace std;

// Define colors
const color skyBlue(77 / 255.0, 213 / 255.0, 240 / 255.0);
const color white(1, 1, 1);
const color red(1, 0, 0);
const color green(0, 1, 0);
const color black(0, 0, 0);
const color yellow(1, 1, 0);
const color grassGreen(26/255.0, 176/255.0, 56/255.0);
const color darkGreen(27/255.0, 81/255.0, 45/255.0);

Engine::Engine() : keys() {
    srand(time(nullptr));
    score = 0; //score initialized at 0
    lives = 3; //lives initialized at 3
    dropTimer = 0.0f; //drop timer
    this->initWindow();
    this->initShaders();
    this->initShapes();
}

Engine::~Engine() {}

unsigned int Engine::initWindow(bool debug) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    glfwWindowHint(GLFW_RESIZABLE, false);

    window = glfwCreateWindow(width, height, "Dropper Game!", nullptr, nullptr); //naming window dropper game
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glfwSwapInterval(1);

    return 0;
}

void Engine::initShaders() {
    shaderManager = make_unique<ShaderManager>();
    shapeShader = this->shaderManager->loadShader("../res/shaders/shape.vert", "../res/shaders/shape.frag", nullptr, "shape");
    shapeShader.use();
    shapeShader.setMatrix4("projection", this->PROJECTION);
    //adding textShader and fontRenderer from confetti button as well
    textShader = shaderManager->loadShader("../res/shaders/text.vert", "../res/shaders/text.frag", nullptr, "text");
    fontRenderer = make_unique<FontRenderer>(shaderManager->getShader("text"), "../res/fonts/MxPlus_IBM_BIOS.ttf", 24);
    textShader.setVector2f("vertex", vec4(100, 100, .5, .5));
}

void Engine::initShapes() {
    // Create player
    user = make_unique<Rect>(shapeShader, vec2(width / 2.0, 50), vec2(200, 30), white);
    drops.clear();
    grass = make_unique<Rect>(shapeShader, vec2(width/2, 50), vec2(width, height / 3), grassGreen);

    // Initialize mountains
    mountains.push_back(make_unique<Triangle>(shapeShader, vec2(width/4, 300), vec2(width, 400), darkGreen));
    mountains.push_back(make_unique<Triangle>(shapeShader, vec2(2*width/3, 300), vec2(width, 500), darkGreen));


    // Init Cloud
    clouds.push_back(Cloud(shapeShader, vec2(200, 500)));
    clouds.push_back(Cloud(shapeShader, vec2(400, 520)));
    clouds.push_back(Cloud(shapeShader, vec2(325, 480)));
    //initializing 3 hearts for the 3 lives
    hearts.push_back(Heart(shapeShader, vec2(25, 200)));
    hearts.push_back(Heart(shapeShader, vec2(75, 200)));
    hearts.push_back(Heart(shapeShader, vec2(125, 200)));

}

//spawnDrop method to randomize the drop size and position
void Engine::spawnDrop() {
    // Spawn a drop at a random x position at the top
    float x = rand() % width;
    float size = rand() % 40 + 15; // range of drop sizes
    color c;
    //choice of 3 random colors
    switch (rand() % 3) {
        case 0: c = red; break;
        case 1: c = yellow; break;
        default: c = green; break;
    }
    drops.push_back(make_unique<Rect>(shapeShader, vec2(x, height + size), vec2(size, size), c));
}

void Engine::processInput() {
    glfwPollEvents();

    for (int key = 0; key < 1024; ++key) {
        if (glfwGetKey(window, key) == GLFW_PRESS)
            keys[key] = true;
        else if (glfwGetKey(window, key) == GLFW_RELEASE)
            keys[key] = false;
    }


    if (keys[GLFW_KEY_ESCAPE])
        glfwSetWindowShouldClose(window, true);


//screen switches to play when S is pressed
    if (screen == start && keys[GLFW_KEY_S])
        screen = play;
//with 0 lives game is over
    if (lives <= 0) {
        screen = over; // move to game over screen
    }
if (screen == play) {
    // Move player with arrow keys
    float speed = 650 * deltaTime;
    if (keys[GLFW_KEY_LEFT])
        user->moveX(-speed);
    if (keys[GLFW_KEY_RIGHT])
        user->moveX(speed);

    // Keep player within screen
    if (user->getPosX() < user->getSize().x / 2)
        user->setPosX(user->getSize().x / 2);
    if (user->getPosX() > width - user->getSize().x / 2)
        user->setPosX(width - user->getSize().x / 2);
}
}

void Engine::update() {
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    if (lives <= 0) return;

    for (Cloud& c : clouds) {
        c.moveXWithinBounds(-1, width);
    }

    // Drop spawning logic
    dropTimer += deltaTime;
    if (dropTimer >= 0.8f) { // spawn every ~0.8 seconds
        spawnDrop();
        dropTimer = 0.0f;
    }

    // Move drops downward
    for (auto &d : drops) {
        d->moveY(-150 * deltaTime);
    }

    // Collision detection
    for (int i = drops.size() - 1; i >= 0; --i) {
        if (drops[i]->isOverlapping(*user)) {
            //increment score when drop is collected
            score += 1;
            drops.erase(drops.begin() + i);
        } else if (drops[i]->getPosY() < 0) {
            // Missed drop
            lives--;
            //erases a heart for each live you lose
            hearts.pop_back();
            drops.erase(drops.begin() + i);
        }
    }

    if (lives <= 0) {
        cout << "Game Over! Final Score: " << score << endl;
    }
}

void Engine::render() {
    glClearColor(skyBlue.red, skyBlue.green, skyBlue.blue, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    //start case taken from confetti button
    switch (screen) {
        case start: {
            string message = "Press s to start";
            // (12 * message.length()) is the offset to center text.
            // 12 pixels is the width of each character scaled by 1.
            // NOTE: This line changes the shader being used to the font shader.
            //  If you want to draw shapes again after drawing text,
            //  you'll need to call shapeShader.use() again first.
            this->fontRenderer->renderText(message, width/2 - (12 * message.length()), height/2, projection, 1, vec3{1, 1, 1});
            break;
        }
//rendering all objects in play screen
        case play: {
            if (lives <= 0) {
                // Optionally draw a “Game Over” rectangle or message here
                glfwSwapBuffers(window);
                return;

            }
            //current score counter on screen
            string message = "Score:" + to_string(score);
            shapeShader.use();
            for (const unique_ptr<Triangle>& m : mountains) {
                m->setUniforms();
                m->draw();
            }

            for (Cloud& c : clouds) {
                c.setUniformsAndDraw();
            }

            for (Heart& h : hearts) {
                h.setUniformsAndDraw();
            }
            grass->setUniforms();
            grass->draw();


            // Draw player
            user->setUniforms();
            user->draw();

            // Draw drops
            for (auto &d : drops) {
                d->setUniforms();
                d->draw();

            }
            this->fontRenderer->renderText(message, width/7 - (12 * message.length()), height/3.8, projection, 0.7, vec3{1, 1, 1});
            break;
        }
        //over case logic from confetti button
        case over: {
            string message = "Game Over! Final score: " + to_string(score);

            this->fontRenderer->renderText(message, width/2 - (12 * message.length()), height/2, projection, 1, vec3{1, 1, 1});
            break;
        }
    }


        glfwSwapBuffers(window);
    }

    bool Engine::shouldClose() {
        return glfwWindowShouldClose(window);
    }


