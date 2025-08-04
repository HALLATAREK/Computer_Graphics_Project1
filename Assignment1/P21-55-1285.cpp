#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
#include <sstream>
#include <iostream> // Include the necessary header for std::cout
float playerX, playerY;

float obstacleX, obstacleY;

float playerJumpSpeed = 0.0f;

const float GRAVITY = -0.0015f;

const float JUMP_FORCE = 0.05f;

bool isDucking = false;

int elapsedTime = 5;  // Time in seconds

int score = 0;

bool gameOver = false;

const int TIMER_INTERVAL = 1000;

int lastSpeedIncreaseTime = 0; // Track last time speed was increased

float objectSpeed = 0.09f; // Initial speed of objects

float speedIncreaseFactor = 1.5f; // Factor by which to increase speed

float gingerbreadScale = 1.0f; // Initial scale

float lollipopScale = 1.0f; // Initial scale

float scaleDirectionGingerbread = 1.0f; // 1 for increasing, -1 for decreasing

float scaleDirectionLollipop = 1.0f; // 1 for increasing, -1 for decreasing

const float scaleSpeed = 0.01f; // Speed of scaling

bool isTimerFrozen = false;

int freezeStartTime = 0;  // Store the time when the freeze started

int currentLives = 5;  // Start with full live



void initializeRandom() {

    srand(static_cast<unsigned>(time(0)));

}

struct Snowflake {

    float x;

    float y;

    float speed;

    float size; // Add size attribute



};



std::vector<Snowflake> snowflakes;



struct MovingObject {

    float x;

    float y;

    float speed;

} tree1, collectable, sock, tree2, lollipop, gingerman,cookie, player;



void initializeObjects() {

    // Trees

       tree1.x = 1.0f;

       tree1.y = -0.77f;    // Just above the white rectangle

       tree1.speed = 0.009f;



       tree2.x = 2.0f;

       tree2.y = -0.5f;   // Slightly lower than the first tree

       tree2.speed = 0.009f;



       // Collectable

       collectable.x = 1.4f;

       collectable.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f; // Random height

       collectable.speed = 0.009f;



       // Christmas Sock

       sock.x = 1.6f;

       sock.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f; // Random height

       sock.speed = 0.009f;



       // Lollipop

       lollipop.x = 1.2f;

       lollipop.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f; // Random height

       lollipop.speed = 0.009f;



       // Gingerbread Man

       gingerman.x = 2.3f;

       gingerman.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f; // Random height

       gingerman.speed = 0.009f;

    cookie.x = 1.8f;

    cookie.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f; // Random height

    cookie.speed = 0.009f;

 //player -0.7f, -0.5f
    
    player.x = -0.7f;
    player.y = -0.5f;


}





void initializeSnowflakes(int count) {

    for (int i = 0; i < count; ++i) {

        Snowflake flake;

        flake.x = static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f; // Random x position

        flake.y = static_cast<float>(rand()) / RAND_MAX; // Random y position (start above the window)

        flake.speed = 0.005f + static_cast<float>(rand()) / RAND_MAX * 0.01f; // Random speed

        snowflakes.push_back(flake);

    }

}

void drawCircle(float cx, float cy, float r, int num_segments) {

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx, cy);  // Center of the circle

    for (int i = 0; i <= num_segments; i++) {

        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);

        float x = r * cosf(theta);  // X coordinate

        float y = r * sinf(theta);  // Y coordinate

        glVertex2f(x + cx, y + cy);  // Add vertex at perimeter

    }

    glEnd();

}

void drawRectangle(float x1, float y1, float x2, float y2) {

    glBegin(GL_QUADS);

    glVertex2f(x1, y1);

    glVertex2f(x2, y1);

    glVertex2f(x2, y2);

    glVertex2f(x1, y2);

    glEnd();

}

void drawEllipse(float cx, float cy, float rx, float ry, int num_segments) {

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx, cy);

    for (int i = 0; i <= num_segments; i++) {

        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);

        float x = rx * cosf(theta);

        float y = ry * sinf(theta);

        glVertex2f(x + cx, y + cy);

    }

    glEnd();

}

void drawCloud(float x, float y) {

    glBegin(GL_POLYGON); // Begin drawing the first ellipse

    glColor3f(1.0f, 1.0f, 1.0f); // Set color to white

    for (int i = 0; i <= 360; i += 10) { // Circle segments

        float angle = i * M_PI / 180.0; // Convert degrees to radians

        float cx = x + 0.1f * cos(angle); // X position of the first ellipse

        float cy = y + 0.05f * sin(angle); // Y position of the first ellipse

        glVertex2f(cx, cy); // Specify the vertex of the ellipse

    }

    glEnd();



    glBegin(GL_POLYGON); // Begin drawing the second ellipse

    for (int i = 0; i <= 360; i += 10) { // Circle segments

        float angle = i * M_PI / 180.0; // Convert degrees to radians

        float cx = x + 0.12f * cos(angle) - 0.05f; // X position of the second ellipse, shifted left

        float cy = y + 0.06f * sin(angle); // Y position of the second ellipse

        glVertex2f(cx, cy); // Specify the vertex of the ellipse

    }

    glEnd();

}





void drawPlayer() {

    float scale = isDucking ? 0.5f : 0.7f;  // Reduced from 0.7f/1.0f to 0.5f/0.7f

        glPushMatrix();

        glTranslatef(0.0f, player.y, 0.0f);

        glScalef(scale, scale, 1.5f);  // Removed the additional 0.8f scaling



        glColor3f(1.0f, 1.0f, 1.0f);

        drawCircle(0.0f, -0.4f, 0.15f, 50);

        drawCircle(0.0f, -0.2f, 0.1f, 50);

        drawCircle(0.0f, -0.05f, 0.08f, 50);



    glColor3f(0.0f, 0.0f, 0.0f); // Set color to black for the eye

        glPointSize(6.0f); // Set the point size for the eye

        glBegin(GL_POINTS);

        glVertex2f(0.02f, -0.03f); // Coordinates for the eye

        glEnd();

        glPointSize(1.0f); // Reset point size to default



        glColor3f(1.0f, 0.5f, 0.0f);

        glBegin(GL_TRIANGLES);

        glVertex2f(0.08f, 0.001);

        glVertex2f(0.08f, -0.05f);

        glVertex2f(0.15f, -0.03f);

    glColor3f(0.0f, 0.0f, 0.0f); // Set color to black

    



        glEnd();



        glColor3f(0.0f, 0.0f, 0.0f);

        glBegin(GL_LINES);

        glVertex2f(0.0f, 0.0f);

        glVertex2f(0.05f, 0.0f);

        glEnd();



        glColor3f(0.0f, 0.0f, 0.0f);

        drawCircle(0.0f, -0.15f, 0.015f, 20);

        drawCircle(0.0f, -0.25f, 0.015f, 20);



        glPopMatrix();




  }void drawLine(float x1, float y1, float x2, float y2) {

      glBegin(GL_LINES);

      glVertex2f(x1, y1);

      glVertex2f(x2, y2);

      glEnd();

  }



void drawStars(int numberOfStars) {

    glColor3f(1.0f, 1.0f, 0.0f); // Set color for stars (yellow)

    for (int i = 0; i < numberOfStars; ++i) {

        float x = static_cast<float>(rand()) / RAND_MAX * 0.4f - 0.9f; // Random X position

        float y = static_cast<float>(rand()) / RAND_MAX * 0.4f + 0.4f; // Random Y position

        glBegin(GL_POINTS); // Begin drawing the star

        glVertex2f(x, y); // Position of the star

        glEnd();

    }

}

void drawCrescent() {

    // Adjust the size and position of the crescent

    float crescentSize = 0.1f;  // Size of the crescent

    float offset = 0.15f;       // Offset for the smaller circle



    // Draw the larger circle (light color)

    glColor3f(1.0f, 1.0f, 0.0f); // Yellow color

    drawCircle(-0.7f, 0.5f, crescentSize, 100);  // Position in top-left



    // Draw the smaller circle (dark color) to create a crescent shape

    glColor3f(0.537f, 0.812f, 0.941f); // Set the color to baby blue

    drawCircle(-0.8f + offset, 0.5f, crescentSize, 100);



    // Add an inner dot to represent detail inside the crescent

    glColor3f(1.0f, 1.0f, 1.0f); // White color for the dot

    drawCircle(-0.75f, 0.5f, 0.03f, 100); // Small dot inside the crescent



    // Draw small stars on the crescent for additional detail

    glColor3f(1.0f, 1.0f, 0.0f); // Yellow for small stars

    float starPositions[6][2] = {

        {-0.78f, 0.52f}, // Star 1

        {-0.73f, 0.55f}, // Star 2

        {-0.76f, 0.48f}, // Star 3

        {-0.74f, 0.53f}, // Star 4

        {-0.77f, 0.50f}, // Star 5

        {-0.70f, 0.51f}  // Star 6

    };



    for (int i = 0; i < 6; ++i) {

        glBegin(GL_POINTS); // Draw each small star

        glVertex2f(starPositions[i][0], starPositions[i][1]);

        glEnd();

    }

    glColor3f(0.8f, 0.8f, 0.8f); // Light gray color for the outline

       drawLine(-0.85f, 0.5f, -0.55f, 0.5f); // Line across the top

       drawLine(-0.85f, 0.5f, -0.85f, 0.4f); // Line down the left side

       drawLine(-0.55f, 0.5f, -0.55f, 0.4f); // Line down the right side

       drawLine(-0.55f, 0.4f, -0.85f, 0.4f); // Line across the bottom

}

void drawTree() {

    glScalef(0.7f, 0.7f, 1.0f);  // Scale down the tree size by 50%



    glColor3f(0.0f, 0.8f, 0.0f);  // Green tree

    glBegin(GL_TRIANGLES);

    glVertex2f(-0.1f, 0.0f);    // Bottom triangle

    glVertex2f(0.1f, 0.0f);

    glVertex2f(0.0f, 0.2f);



    glVertex2f(-0.08f, 0.1f);   // Middle triangle

    glVertex2f(0.08f, 0.1f);

    glVertex2f(0.0f, 0.3f);



    glVertex2f(-0.06f, 0.2f);   // Top triangle

    glVertex2f(0.06f, 0.2f);

    glVertex2f(0.0f, 0.4f);

    glEnd();



    // Trunk

    glColor3f(0.5f, 0.35f, 0.05f);  // Brown trunk

    glBegin(GL_QUADS);

    glVertex2f(-0.03f, -0.05f);

    glVertex2f(0.03f, -0.05f);

    glVertex2f(0.03f, 0.0f);

    glVertex2f(-0.03f, 0.0f);

    glEnd();

}



void updateScaling() {

    // Update gingerbread man scale

    gingerbreadScale += scaleSpeed * scaleDirectionGingerbread;

    if (gingerbreadScale > 0.9f) { // Maximum size

        scaleDirectionGingerbread = -1.0f; // Start decreasing size

    } else if (gingerbreadScale < 0.8f) { // Minimum size

        scaleDirectionGingerbread = 1.0f; // Start increasing size

    }



    // Update lollipop scale

    lollipopScale += scaleSpeed * scaleDirectionLollipop;

    if (lollipopScale > 0.9f) { // Maximum size

        scaleDirectionLollipop = -1.0f; // Start decreasing size

    } else if (lollipopScale < 0.8f) { // Minimum size

        scaleDirectionLollipop = 1.0f; // Start increasing size

    }

}

void drawChocolateChips(float x, float y) {

    glColor3f(0.35f, 0.16f, 0.14f); // Dark brown color for chocolate chips

    glBegin(GL_POINTS);

    

    // Chocolate chip positions

    glVertex2f(x - 0.05f, y + 0.05f); // Chip 1

    glVertex2f(x + 0.05f, y - 0.05f); // Chip 2

    glVertex2f(x + 0.03f, y + 0.03f); // Chip 3

    glVertex2f(x - 0.03f, y - 0.03f); // Chip 4

    glVertex2f(x + 0.0f, y + 0.1f);    // Chip 5

    glEnd();

    glPointSize(1.0f);

}



// Function to draw the mini cookie

void drawMiniCookie(float x, float y) {

    glScalef(0.5f, 0.5f, 1.0f);  // Scale down the tree size by 50%

    glColor3f(0.8f, 0.52f, 0.25f); // Brown color for the cookie

    drawCircle(x, y, 0.1f, 50); // Draw the cookie base



    // Draw chocolate chips as points

    drawChocolateChips(x, y);

}

void drawGrass(float x, float y) {

    // Draw blades of grass using triangles

    glBegin(GL_TRIANGLES);

    

    // First blade of grass

    glColor3f(0.0f, 0.5f, 0.0f); // Green color

    glVertex2f(x, y);           // Bottom left

    glVertex2f(x - 0.03f, y + 0.2f); // Top

    glVertex2f(x + 0.03f, y);         // Bottom right

    

    // Second blade of grass (slightly offset)

    glVertex2f(x + 0.1f, y);     // Bottom left

    glVertex2f(x + 0.03f, y + 0.2f); // Top

    glVertex2f(x + 0.13f, y);    // Bottom right



    // Third blade of grass (further offset)

    glVertex2f(x + 0.05f, y);    // Bottom left

    glVertex2f(x + 0.08f, y + 0.2f); // Top

    glVertex2f(x + 0.11f, y);     // Bottom right

    glEnd();

    

    // Draw grass clump (additional blades)

    glBegin(GL_TRIANGLES);

    glColor3f(0.0f, 0.4f, 0.0f); // Darker green for clump

    glVertex2f(x - 0.05f, y);           // Bottom left

    glVertex2f(x - 0.1f, y + 0.2f); // Top

    glVertex2f(x - 0.03f, y);         // Bottom right



    glVertex2f(x + 0.03f, y);     // Bottom left

    glVertex2f(x + 0.1f, y + 0.2f); // Top

    glVertex2f(x + 0.06f, y);    // Bottom right

    glEnd();



    // Draw flowers (as small circles)

    glColor3f(1.0f, 0.0f, 0.0f); // Red color for flowers

    for (int i = 0; i < 2; ++i) { // Draw 2 flowers

        float flowerX = x + static_cast<float>(rand()) / RAND_MAX * 0.1f - 0.05f; // Random X offset for flower

        float flowerY = y + 0.2f + static_cast<float>(rand()) / RAND_MAX * 0.05f; // Position above grass

        drawCircle(flowerX, flowerY, 0.02f, 10); // Small flower

    }



    // Draw lines for grass stems

    glColor3f(0.0f, 0.3f, 0.0f); // Darker green for lines

    drawLine(x, y, x, y + 0.2f); // Line for the first blade

    drawLine(x + 0.1f, y, x + 0.1f, y + 0.2f); // Line for the second blade

    drawLine(x + 0.05f, y, x + 0.05f, y + 0.2f); // Line for the third blade

}

int colorDirection = 1; // Direction of color change (1 for increasing, -1 for decreasing)





void drawCollectable() {

    static float colorState = 0.0f; // Static variable to hold the color state

       static float increment = 0.01f;  // Increment value for color change



       // Update the color state

       colorState += increment; // Increment by a fixed value

       if (colorState > 1.0f) {

           colorState = 0.0f; // Reset to 0 when it exceeds 1

       }



       glScalef(0.5f, 0.5f, 1.0f);  // Scale down the collectable size



       // Change color based on the color state

       glColor3f(0.0f, colorState, 1.0f - colorState);  // Blue potion (transition to red)

       drawCircle(0.0f, 0.05f, 0.05f, 30); // Draw the potion



       glColor3f(1.0f, 1.0f - colorState, 0.0f);  // Red lollipop (transition to green)

       drawCircle(0.0f, 0.02f, 0.02f, 20); // Draw the lollipop



       glColor3f(0.0f, 0.0f, 0.0f);  // Cork color

       glBegin(GL_QUADS);  // Draw cork

       glVertex2f(-0.01f, 0.0f);

       glVertex2f(-0.01f, 0.1f);

       glVertex2f(0.01f, 0.0f);

       glVertex2f(0.01f, 0.1f);

       glEnd();



       glColor3f(1.0f, 1.0f, 1.0f);  // White color for the "X"

       glBegin(GL_LINES);  // Start drawing lines for the "X"

       // Line from top-left to bottom-right

       glVertex2f(-0.02f, 0.08f);  // Start point (top-left)

       glVertex2f(0.02f, 0.02f);   // End point (bottom-right)



       // Line from bottom-left to top-right

       glVertex2f(-0.02f, 0.02f);  // Start point (bottom-left)

       glVertex2f(0.02f, 0.08f);   // End point (top-right)

       glEnd();

    }



void drawChristmasSock() {

    glScalef(0.5f, 0.5f, 1.0f);  // Scale down the tree size by 50%



    // Draw the main body of the sock (red part)

    glColor3f(1.0f, 0.0f, 0.0f);  // Red color

    glBegin(GL_QUADS);

    glVertex2f(0.0f, 0.0f);

    glVertex2f(-0.05f, 0.0f);

    glVertex2f(-0.05f, -0.1f);

    glVertex2f(0.0f, -0.1f);

 

    // Draw the bottom (toe part of the sock)

    // Draw the top part of the sock (white cuff)

    glColor3f(1.0f, 1.0f, 1.0f);  // White color

    drawRectangle(-0.05f, 0.0f, 0.0f, 0.05f);  // Cuff of the sock

    drawRectangle(-0.05f, 0.0f, 0.0f, 0.05f);  // Cuff of the sock

    glColor3f(0.0f, 0.0f, 0.0f);  // Black color for the line

        glBegin(GL_LINES);

            glVertex2f(-0.025f, 0.0f);  // Start at the top of the cuff

            glVertex2f(-0.025f, -0.1f);  // End at the bottom of the toe

    glColor3f(0.0f, 0.0f, 0.0f);  // White color

    drawCircle(-0.02f, -0.093f, 0.03f, 20);

}





// Function to draw Health (Lollipop)

void drawLollipop() {

    glScalef(lollipopScale, lollipopScale, 1.0f); // Scale based on current scale factor



    glColor3f(1.0f, 0.0f, 0.0f);  // Red lollipop

    drawCircle(0.0f, 0.05f, 0.05f, 20);  // Lollipop

    glColor3f(0.0f, 1.0f, 0.0f);  // Red lollipop

    drawCircle(0.0f, 0.02f, 0.02f, 20);

    glColor3f(0.9f, 0.9f, 0.9f);  // White stick

    glBegin(GL_LINES);  // Stick

    glVertex2f(0.0f, 0.0f);

    glVertex2f(0.0f, -0.1f);

    

  



    glEnd();

}







// Function to draw an ellipse (used for arms and legs)

void drawGingerman(){

    glScalef(gingerbreadScale, gingerbreadScale, 1.0f); // Scale based on current scale factor



    glColor3f(0.8f, 0.5f, 0.3f);  // Gingerbread brown color

    drawCircle(0.0f, 0.05f, 0.05f, 30);

    drawCircle(0.0f, -0.05f, 0.09f, 30);

    

    glColor3f(0.1f, 0.5f, 0.3f);  //reglo

    glBegin(GL_QUADS);

           // Quad for circle at (-0.05, -0.15)

           glVertex2f(-0.05f - 0.03f, -0.15f - 0.03f); // Bottom left

           glVertex2f(-0.05f + 0.03f, -0.15f - 0.03f); // Bottom right

           glVertex2f(-0.05f + 0.03f, -0.15f + 0.03f); // Top right

           glVertex2f(-0.05f - 0.03f, -0.15f + 0.03f); // Top left

       glEnd();



       // Draw the second circle as a quad

       glBegin(GL_QUADS);

           // Quad for circle at (0.05, -0.15)

           glVertex2f(0.05f - 0.03f, -0.15f - 0.03f); // Bottom left

           glVertex2f(0.05f + 0.03f, -0.15f - 0.03f); // Bottom right

           glVertex2f(0.05f + 0.03f, -0.15f + 0.03f); // Top right

           glVertex2f(0.05f - 0.03f, -0.15f + 0.03f); // Top left

       glEnd();



       // Draw the third circle as a quad

    drawCircle(-0.07f,-0.01f, 0.03f, 30);

      drawCircle(0.07f, -0.01f, 0.03f, 30);

    glColor3f(0.1f, 0.1f, 0.1f);

    glPointSize(6.0f); // Set the point size for the eye

    glBegin(GL_POINTS);

    glVertex2f(0.0f, -0.04f); // Coordinates for the eye

    glVertex2f(0.0f, -0.09f); // Coordinates for the eye



    glEnd();

    glPointSize(1.0f); // Reset point size to default

    drawCircle(-0.02f, 0.06f, 0.01f, 30);//eyes

    drawCircle(0.02f, 0.06f, 0.01f, 30);//eyes

    glBegin(GL_LINES);  // Stick

    glVertex2f(-0.02f, 0.03f);

    glVertex2f(0.03f, 0.03f);

    

    glEnd();



}

float treeX = 1.0f, collectableX = 1.5f, sockX = 2.0f, lollipopX = 2.5f, gingermanX = 3.0f;

float treeSpeed = 0.01f, collectableSpeed = 0.01f, sockSpeed = 0.01f, lollipopSpeed = 0.01f, gingermanSpeed=0.01f;







int num_snowflakes = 100;          // Number of snowflakes

float snow_accumulation = -0.7f;   // Snow accumulation height



// Initialize snowflakes with random positions and speeds

void initializeSnowflakes() {

    for (int i = 0; i < num_snowflakes; ++i) {

        Snowflake flake;

        flake.x = static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f;  // Random X position [-1, 1]

        flake.y = static_cast<float>(rand()) / RAND_MAX * 1.5f;         // Random Y position [0, 1.5]

        flake.speed = 0.01f + static_cast<float>(rand()) / RAND_MAX * 0.005f; // Random speed

        flake.size = 0.001f + static_cast<float>(rand()) / RAND_MAX * 0.02f;   // Random size

        snowflakes.push_back(flake);

    }

}





void updateSnowflakes() {

    for (auto& flake : snowflakes) {

        flake.y -= flake.speed;



        // Reset snowflake when it goes out of view

        if (flake.y < snow_accumulation) {

            flake.y = 1.5f; // Start again at the top

            flake.x = static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f; // New random X position

        }

    }

}



void drawSnowflakes() {

    glColor3f(1.0f, 1.0f, 1.0f); // White snowflakes

    for (const auto& flake : snowflakes) {

        drawCircle(flake.x, flake.y, flake.size, 20);

    }

}



void drawBottomSnow() {

    glColor3f(1.0f, 1.0f, 1.0f);  // White color for snow

    glBegin(GL_QUADS);

    glVertex2f(-1.0f, -1.0f);  // Bottom-left corner

    glVertex2f(1.0f, -1.0f);   // Bottom-right corner

    glVertex2f(1.0f, -0.8f);   // Top-right corner of the rectangle (lower than before)

    glVertex2f(-1.0f, -0.8f);  // Top-left corner

    glEnd();

}

void updatePlayer() {

    // Apply gravity and update position

    playerJumpSpeed += GRAVITY;

    player.y += playerJumpSpeed;

    

    // Ground collision

    if (player.y < 0.0f) {

        player.y = 0.0f;

        playerJumpSpeed = 0.0f;

    }

    

    if (isDucking) {

        player.y = player.y - 0.1f;  // Ducking lowers the player slightly

    }



}





void keyboard(unsigned char key, int x, int y) {

    switch(key) {

        case ' ':  // Spacebar for jump

            if (player.y == 0.0f) {  // Only allow jumping when on the ground

                playerJumpSpeed = JUMP_FORCE;

            }

            break;

    }

}

void drawScene() {

    // Background

    glColor3f(0.6f, 0.8f, 1.0f);

    drawRectangle(-1.0f, -1.0f, 1.0f, 1.0f);



    // Draw snowflakes

    glColor3f(1.0f, 1.0f, 1.0f); // White color for snowflakes

    for (const auto& flake : snowflakes) {

        glPushMatrix();

        glTranslatef(flake.x, flake.y, 0.0f);

        drawCircle(0.0f, 0.0f, flake.size, 10);

        glPopMatrix();

    }



    // Draw objects

    glPushMatrix();

    glTranslatef(tree1.x, tree1.y, 0.0f);

    drawTree();

    glPopMatrix();



    glPushMatrix();

    glTranslatef(tree2.x, tree2.y, 0.0f);

    drawTree();

    glPopMatrix();



    glPushMatrix();

    glTranslatef(collectable.x, collectable.y, 0.0f);

    drawCollectable();

    glPopMatrix();



    drawPlayer();

}



void specialKeys(int key, int x, int y) {

    switch(key) {

        case GLUT_KEY_UP:

            if (playerY == 0.0f) {  // Only allow jumping when on the ground

                playerJumpSpeed = JUMP_FORCE;

            }

            break;

        case GLUT_KEY_DOWN:

            isDucking = true;

            break;

    }

}



void specialKeysUp(int key, int x, int y) {

    switch(key) {

        case GLUT_KEY_DOWN:

            isDucking = false;

            break;

    }

}

    bool checkCollision(float playerX, float playerY, float objectX, float objectY, float objectWidth) {
        float leftA = player.x - 0.1f;
        float rightA = player.x + 0.1f;
        float topA = player.y - 0.5f;
        float bottomA = player.y -0.5 - 0.3f ;
        
        float leftB = objectX - 0.1f;
        float rightB = objectX + 0.1f;
        float topB = objectY + 0.1f;
        float bottomB = objectY - 0.1f;
        

        return (leftA < rightB &&
                rightA > leftB &&
                bottomA < topB &&
                topA > bottomB);
        
    }

float barWidth = 0.5f;  // Full width of the lives bar

float barHeight = 0.05f;  // Height of the bar



void drawFullLivesBar() {

    float barX = 0.3f;  // X position of the bar

    float barY = 0.9f;  // Y position of the bar (near the top)



    // Draw the green bar for full lives

    glColor3f(0.0f, 1.0f, 0.0f);  // Green color for full lives

    glBegin(GL_QUADS);

        glVertex2f(barX, barY);

        glVertex2f(barX + barWidth, barY);

        glVertex2f(barX + barWidth, barY - barHeight);

        glVertex2f(barX, barY - barHeight);

    glEnd();

}



void decrementLivesBar() {

    // Decrease the bar width and height

    barWidth -= 0.1f;



    // Ensure the values do not go below zero

    if (barWidth < 0.0f) barWidth = 0.0f;

}



void incrementLivesBar() {

    // Decrease the bar width and height

    barWidth += 0.1f;

    barHeight += 0.01f;



    if (barWidth < 0.05f) barWidth = 0.5f;

    if (barHeight < barHeight) barHeight = 0.05f;

}







bool isGameOver = false;

bool isGameWon = false;

const float winTime = 15.0f; // Time limit to win the game





void checkWin() {
   
    if (isGameOver) {
        if(elapsedTime==0){
            glColor3f(1.0f, 0.0f, 0.0f); // Red color for "Game Over"
            
            // Render the "Game Over" text
            glRasterPos2f(-0.1f, 0.0f); // Position the text in the center
            const char* message = "Game Over";
            for (const char* c = message; *c != '\0'; ++c) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c); // Draw each character
            }
            
        } }else if (isGameWon) {
     
            glColor3f(0.0f, 1.0f, 0.0f); // Green color for "You Win!"

            // Render the "You Win!" text
            glRasterPos2f(-0.1f, 0.0f); // Position the text in the center
            const char* message = "You Win!";
            for (const char* c = message; *c != '\0'; ++c) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c); // Draw each character
            }
            glColor3f(1.0f, 1.0f, 1.0f); // White color for the score
            glRasterPos2f(-0.1f, -0.1f); // Position for the score
            std::string scoreMessage = "Score: " + std::to_string(score);
            for (const char* c = scoreMessage.c_str(); *c != '\0'; ++c) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c); // Draw each character
            }
        }

        // Display the score below the message
    

}



void stopGame() {

        isGameOver = true; // Set game state to "Game Over"
    elapsedTime=0;
    

}

bool isInvincible = false; // Flag to track invincibility

float invincibilityStartTime = 0.0f; // Start time of invincibility

const float invincibilityDuration = 5000.0f; // Duration in milliseconds (5 seconds)



void updateObjects() {

    tree1.x -= tree1.speed;

    collectable.x -= collectable.speed;

    sock.x -= sock.speed;

    lollipop.x -= lollipop.speed;

    tree2.x -= tree2.speed;

    gingerman.x -= gingerman.speed;

    cookie.x-=cookie.speed;

 

    float playerX = -2.0f; // X-coordinate of the player

    if (!isGameOver&&!isGameWon) {

        if (checkCollision(playerX, playerY, tree1.x, tree1.y, 0.01f)) {

                    if (!isInvincible) { // Only take damage if not invincible

                        std::cout << "Collision detected with Tree 1!" << std::endl;



                        // Decrease lives only if there are lives remaining

                        if (currentLives > 0) {

                            decrementLivesBar();

                            currentLives--;

                            std::cout << "Lives remaining: " << currentLives << std::endl;



                            // Check if all lives are lost after decrement

                            if (currentLives <= 0) {

                                std::cout << "Game Over" << std::endl;

                                stopGame(); // Call stopGame to handle game-over logic

                            }

                        }

                    }

                    tree1.x = 1.5f;

                }



                // Check collision with the second tree

                if (checkCollision(playerX, playerY, tree2.x, tree2.y, 0.01f)) {

                    if (!isInvincible) { // Only take damage if not invincible

                        std::cout << "Collision detected with Tree 2!" << std::endl;



                        // Decrease lives only if there are lives remaining

                        if (currentLives > 0) {

                            decrementLivesBar();

                            currentLives--;

                            std::cout << "Lives remaining: " << currentLives << std::endl;



                            // Check if all lives are lost after decrement

                            if (currentLives <= 0) {

                                std::cout << "Game Over" << std::endl;

                                stopGame(); // Call stopGame to handle game-over logic

                            }

                        }

                    }

                    tree2.x = 1.5f;

                }

        if (checkCollision(playerX, playerY, collectable.x, collectable.y,0.1f)) {

            score++;  // Increment score

            collectable.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            collectable.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

            

        }

        if (checkCollision(playerX, playerY, gingerman.x, gingerman.y,0.05f)) {

            isInvincible = true; // Set invincibility

                   invincibilityStartTime = glutGet(GLUT_ELAPSED_TIME); // Get the current time

            gingerman.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            gingerman.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (checkCollision(playerX, playerY, lollipop.x, lollipop.y,0.16f)) {

            score++;

            lollipop.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            lollipop.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (checkCollision(playerX, playerY, cookie.x, cookie.y,0.1f)) {

            incrementLivesBar();
            if(currentLives<5 && currentLives>0){
                currentLives++;
            }
            cookie.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            cookie.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (checkCollision(playerX, playerY, sock.x, sock.y,0.1f)) {

            if (!isTimerFrozen) {

                isTimerFrozen = true;

                freezeStartTime = glutGet(GLUT_ELAPSED_TIME);

                

                

                sock.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

                sock.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

            }}

        

        if (isInvincible) {

                    float currentTime = glutGet(GLUT_ELAPSED_TIME); // Get current time

                    if (currentTime - invincibilityStartTime >= invincibilityDuration) {

                        isInvincible = false; // Reset invincibility after 5 seconds

                        std::cout << "Invincibility has expired." << std::endl;

                    }

                }

        

        



        updatePlayer();

        updateSnowflakes();



        if (tree1.x < -1.1f) {

            tree1.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

        }

        if (collectable.x < -1.1f) {

            collectable.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            collectable.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (sock.x < -1.1f) {

            sock.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            sock.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (lollipop.x < -1.1f) {

            lollipop.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            lollipop.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (tree2.x < -1.1f) {

            tree2.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

        }

        if (gingerman.x < -1.1f) {

            gingerman.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            gingerman.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

        if (cookie.x < -1.1f) {

            cookie.x = 1.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));

            cookie.y = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)) - 0.2f;

        }

    }



    int currentTime = elapsedTime; // Get the current elapsed time

      if (currentTime - lastSpeedIncreaseTime >= 15) { // Check if 15 seconds have passed

          tree1.speed *= speedIncreaseFactor; // Increase speed of tree1

          tree2.speed *= speedIncreaseFactor; // Increase speed of tree2

          collectable.speed *= speedIncreaseFactor; // Increase speed of collectable

          lollipop.speed *= speedIncreaseFactor; // Increase speed of tree2

          gingerman.speed *= speedIncreaseFactor; // Increase speed of tree2

          cookie.speed *= speedIncreaseFactor; // Increase speed of collectable



          lastSpeedIncreaseTime = currentTime; // Update last speed increase time

      }

    glutPostRedisplay();  // Redraw the screen

}

// Function to draw text on the screen

void drawText(const char *text, float x, float y) {

    glRasterPos2f(x, y);

    for (const char *c = text; *c != '\0'; c++) {

        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    }

    }

  


void timerFunction(int value) {

    if (isTimerFrozen) {
        // Check if 10 seconds have passed since the timer freeze started
        if (glutGet(GLUT_ELAPSED_TIME) - freezeStartTime >= 5000) {  // 10 seconds in milliseconds
            isTimerFrozen = false;  // Unfreeze the timer
        }
    } else {
        // Regular timer logic (decrement elapsed time)
        elapsedTime -= 1;

        // Ensure elapsedTime doesn't go below 0
        if (elapsedTime < 0) {
            elapsedTime = 0;  // Clamp to 0
        }

        // Logic for increasing object speed, etc.
        if (elapsedTime - lastSpeedIncreaseTime >= 30) {
            objectSpeed *= speedIncreaseFactor;  // Increase object speed
            lastSpeedIncreaseTime = elapsedTime;
        }

        // Check game over condition
        if (elapsedTime == 0) {
            isGameOver = true;
        }

        // Check game win condition
        if (elapsedTime >= 40 && !isGameWon) {
            isGameWon = true;  // Set the game win condition
        }
    }

    // Redisplay and set the next timer interval
    glutPostRedisplay();
    glutTimerFunc(TIMER_INTERVAL, timerFunction, 0);
}





void drawTimer() {

    std::stringstream timerStream;

    timerStream << "Time: " << elapsedTime << "s";  // Create the timer text

    std::string timerText = timerStream.str();



    glColor3f(1.0f, 1.0f, 1.0f);  // Set color for the text

    glRasterPos2f(-0.9f, 0.8f);  // Position for the timer in the top left



    for (char c : timerText) {

        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);  // Draw each character

    }

}

void drawScore() {

    std::stringstream scoreStream;

    scoreStream << "Score: " << score;

    std::string scoreText = scoreStream.str();



    glColor3f(1.0f, 1.0f, 1.0f);  // Set color for the text (white)

    glRasterPos2f(-0.1f, 0.8f);  // Position for the score in the top middle



    for (char c : scoreText) {

        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);  // Draw each character

    }

}





void display() {

    glClear(GL_COLOR_BUFFER_BIT); // Clear screen



    // Draw player

    glPushMatrix();

    glTranslatef(-0.7f, -0.5f, 0.0f);  // Position player on the left

    drawPlayer();

    glPopMatrix();

    checkWin();    // Draw tree1 (Top tree)

    glPushMatrix();

    glTranslatef(tree1.x, tree1.y, 0.0f);  // Move tree1 to the left and top

    drawTree();

    glPopMatrix();

    // Draw clouds at different positions

        drawCloud(0.1f, 0.5f); // First cloud

        drawCloud(0.5f, 0.5f);  // Second cloud



        // Draw a star



    // Draw tree2 (Bottom tree)

    glPushMatrix();

    glTranslatef(tree2.x, tree2.y, 0.0f);  // Move tree2 to the left and bottom

    drawTree();

    glPopMatrix();

    drawFullLivesBar();  // Display the current lives



        // Draw "Health" label beside the coins

        drawText("Health", 0.15f, 0.83f);

    // Draw collectable (Potion)

    glPushMatrix();

    glTranslatef(collectable.x, collectable.y, 0.0f);  // Move collectable to the left

    drawCollectable();

    glPopMatrix();



    // Draw Christmas sock (Powerup)

    glPushMatrix();

    glTranslatef(sock.x, sock.y, 0.0f);  // Move sock to the left

    drawChristmasSock();

    glPopMatrix();

    drawGrass(-1.0f, -0.8f); // Adjust position as needed



    // Draw lollipop (Health)

    glPushMatrix();

    glTranslatef(lollipop.x, lollipop.y, 0.0f);  // Move lollipop to the left

    drawLollipop();

    glPopMatrix();

    

  

    // Draw gingerbread man (Collectable/Powerup)

    glPushMatrix();

    glTranslatef(gingerman.x, gingerman.y, 0.0f);  // Move gingerman to the left

    drawGingerman();

    glPopMatrix();

    

    glPushMatrix();

    glTranslatef(cookie.x, cookie.y, 0.0f);  // Move gingerman to the left

    drawMiniCookie(0.0f, 0.0f);

    glPopMatrix();

    

    drawSnowflakes();

    drawBottomSnow();

    drawTimer();

    drawCrescent();

    updateScaling(); // Call the scaling update function

    drawScore();  // Add this line to draw the score

    glutSwapBuffers();  // Swap the buffers

}



void timer(int value) {

    elapsedTime += TIMER_INTERVAL / 1000; // Increment elapsed time in seconds

    updateSnowflakes();

    updateObjects();

    glutPostRedisplay();

    glutTimerFunc(TIMER_INTERVAL, timer, 0);

}

void updatePlayerPosition() {

    playerY += playerJumpSpeed;

    playerJumpSpeed += GRAVITY;



    // Prevent player from going below the ground

    if (playerY < -0.4f) {

        playerY = -0.4f;

        playerJumpSpeed = 0.0f;

    }

}

void updateMovingObjects() {

    tree1.x -= tree1.speed;

    tree2.x -= tree2.speed;



    if (tree1.x < -1.0f) {

        tree1.x = 2.0f;  // Reset position

    }

    if (tree2.x < -1.0f) {

        tree2.x = 2.0f;  // Reset position

    }



    // Collectable items movement

    collectable.x -= collectable.speed;

    sock.x -= sock.speed;

    lollipop.x -= lollipop.speed;

    gingerman.x -= gingerman.speed;



    // Reset positions for collectable items

    if (collectable.x < -1.0f) {

        collectable.x = 2.0f;

        collectable.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f;  // New random height

    }

    if (sock.x < -1.0f) {

        sock.x = 2.0f;

        sock.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f;  // New random height

    }

    if (lollipop.x < -1.0f) {

        lollipop.x = 2.0f;

        lollipop.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f;  // New random height

    }

    if (gingerman.x < -1.0f) {

        gingerman.x = 2.0f;

        gingerman.y = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.3f;  // New random height

    }

   

 

}





void idle() {

    updatePlayerPosition();

    updateMovingObjects();

    glutPostRedisplay();  // Request a redraw

}



// Main function to initialize OpenGL and start the program

int main(int argc, char** argv) {

    initializeRandom();  // Seed random number generator

    initializeObjects(); // Initialize positions and speeds

    initializeSnowflakes();  // Initialize snowflakes

    initializeSnowflakes(50);  // Create 50 snowflakes



        glutIdleFunc(updateObjects);

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(800, 600);

    glutCreateWindow("Moving Objects in 2D Game");

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);  // Register keyboard function

    glutSpecialFunc(specialKeys);  // Register special keys function

    glutSpecialUpFunc(specialKeysUp);  // Register special keys up function

    glutTimerFunc(TIMER_INTERVAL, timerFunction, 0);



    glClearColor(0.537f, 0.812f, 0.941f, 1.0f);  // Set the clear color to baby blue

    glutMainLoop();  // Enter the event loop

    float playerX, playerY; // Player coordinates

        playerX = 10.0f; // Example value for player's x-coordinate



       playerY = 20.0f; // Example value for player's y-coordinate

       tree1.x = 15.0f; // Example value for tree's x-coordinate

       tree1.y = 25.0f; // Example value for tree's y-coordinate



       // Check for collision

        return 0;

}
