#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#define CLEAR "cls"
#else
#include <unistd.h>
#define CLEAR "clear"
#endif

using namespace std;

const int WIDTH = 80;
const int HEIGHT = 40;
const float PI = 3.14159265359f;

void setCursorPosition(int x, int y) {
#ifdef _WIN32
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT), coord);
#else
    printf("\033[%d;%dH", y + 1, x + 1);
#endif
}

void setColor(int colorCode) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT), colorCode);
#else
    printf("\033[%dm", colorCode);
#endif
}

void resetColor() {
#ifdef _WIN32
    setColor(7);
#else
    printf("\033[0m");
#endif
}

class BlackHole {
private:
    float centerX, centerY;
    float eventHorizonRadius;
    float accretionDiskRadius;
    float rotationAngle;
    
public:
    BlackHole(float x, float y, float radius) 
        : centerX(x), centerY(y), eventHorizonRadius(radius), 
          accretionDiskRadius(radius * 3.5f), rotationAngle(0) {}
    
    void update(float deltaTime) {
        rotationAngle += deltaTime * 2.0f;
        if (rotationAngle > 2 * PI) rotationAngle -= 2 * PI;
    }
    
    char getPixel(float x, float y, int& color) {
        float dx = x - centerX;
        float dy = (y - centerY) * 1.8f; // Aspect ratio correction
        float distance = sqrt(dx * dx + dy * dy);
        
        // Event Horizon (Black Hole itself)
        if (distance < eventHorizonRadius) {
            color = 0; // Black
            return ' ';
        }
        
        // Gravitational Lensing Effect
        float angle = atan2(dy, dx);
        float bentAngle = angle + (eventHorizonRadius * 2.0f) / distance;
        
        // Accretion Disk
        if (distance < accretionDiskRadius && distance > eventHorizonRadius * 1.2f) {
            float diskAngle = angle + rotationAngle + distance * 0.3f;
            float intensity = (cos(diskAngle * 3.0f) + 1.0f) / 2.0f;
            intensity *= (1.0f - (distance - eventHorizonRadius) / accretionDiskRadius);
            
            // Color based on temperature (distance from center)
            if (intensity > 0.7f) {
                color = 15; // Bright white (hottest)
                return '@';
            } else if (intensity > 0.5f) {
                color = 14; // Yellow
                return '#';
            } else if (intensity > 0.3f) {
                color = 12; // Red
                return '*';
            } else if (intensity > 0.15f) {
                color = 4; // Dark red
                return '.';
            }
        }
        
        // Photon Sphere (ring of light)
        float photonSphere = eventHorizonRadius * 1.5f;
        if (abs(distance - photonSphere) < 0.5f) {
            float glowIntensity = 1.0f - abs(distance - photonSphere) / 0.5f;
            if (glowIntensity > 0.6f) {
                color = 11; // Cyan
                return 'o';
            }
        }
        
        // Hawking Radiation sparkles
        if (distance < eventHorizonRadius * 1.3f && distance > eventHorizonRadius) {
            int sparkle = (int)(x * 37.0f + y * 73.0f + rotationAngle * 100) % 100;
            if (sparkle < 3) {
                color = 15;
                return '.';
            }
        }
        
        // Background stars
        int starSeed = (int)(x * 17.0f + y * 31.0f) % 200;
        if (starSeed < 2) {
            color = 15;
            return '.';
        }
        
        color = 0;
        return ' ';
    }
    
    void render(char screen[][WIDTH], int colors[][WIDTH]) {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                int color;
                screen[y][x] = getPixel(x, y, color);
                colors[y][x] = color;
            }
        }
    }
};

void renderFrame(char screen[][WIDTH], int colors[][WIDTH]) {
    system(CLEAR);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            setColor(colors[y][x]);
            cout << screen[y][x];
        }
        cout << endl;
    }
    resetColor();
    
    cout << "\n🌌 Black Hole Simulation - Gravitational Lensing & Accretion Disk 🌌" << endl;
    cout << "Press Ctrl+C to exit" << endl;
}

int main() {
    char screen[HEIGHT][WIDTH];
    int colors[HEIGHT][WIDTH];
    
    BlackHole blackHole(WIDTH / 2.0f, HEIGHT / 2.0f, 5.0f);
    
    const float FPS = 30.0f;
    const float frameTime = 1.0f / FPS;
    
    cout << "Initializing Black Hole Simulation..." << endl;
    this_thread::sleep_for(chrono::milliseconds(1000));
    
    while (true) {
        auto startTime = chrono::high_resolution_clock::now();
        
        blackHole.update(frameTime);
        blackHole.render(screen, colors);
        renderFrame(screen, colors);
        
        auto endTime = chrono::high_resolution_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(endTime - startTime);
        
        int sleepTime = (int)(frameTime * 1000) - elapsed.count();
        if (sleepTime > 0) {
            this_thread::sleep_for(chrono::milliseconds(sleepTime));
        }
    }
    
    return 0;
}