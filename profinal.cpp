#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void drawShape(unsigned int shaderProgram, unsigned int VAO, unsigned int VBO,
    float* verts, int count, float r, float g, float b);

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

const char* vertexShaderSource =
"#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos, 1.0);\n"
"}\0";

const char* fragmentShaderSource =
"#version 330 core\n"
"out vec4 FragColor;\n"
"uniform vec3 uColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(uColor, 1.0);\n"
"}\n\0";

// Helper: NDC coordinate helper (pixel to NDC)
// We'll just work in NDC directly for simplicity

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef _APPLE_
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
        "2D Lab Room - Sumiya Akter | ID: 41230201045", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // --- Shader setup ---
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // --- VAO/VBO ---
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 1000 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    // ===================== RENDER LOOP =====================
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);
        glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shaderProgram);

        // ---- 1. FLOOR (light beige) ----
        float floor[] = {
            -0.95f, -0.95f, 0.0f,
             0.95f, -0.95f, 0.0f,
             0.95f, -0.10f, 0.0f,
            -0.95f, -0.95f, 0.0f,
             0.95f, -0.10f, 0.0f,
            -0.95f, -0.10f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, floor, 6, 0.87f, 0.78f, 0.65f);

        // ---- 2. WALLS (back wall - light gray) ----
        float backWall[] = {
            -0.95f, -0.10f, 0.0f,
             0.95f, -0.10f, 0.0f,
             0.95f,  0.95f, 0.0f,
            -0.95f, -0.10f, 0.0f,
             0.95f,  0.95f, 0.0f,
            -0.95f,  0.95f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, backWall, 6, 0.82f, 0.82f, 0.85f);

        // ---- 3. CEILING ----
        float ceiling[] = {
            -0.95f, 0.88f, 0.0f,
             0.95f, 0.88f, 0.0f,
             0.95f, 0.95f, 0.0f,
            -0.95f, 0.88f, 0.0f,
             0.95f, 0.95f, 0.0f,
            -0.95f, 0.95f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, ceiling, 6, 0.70f, 0.70f, 0.75f);

        // ---- 4. BLACKBOARD (dark green, front/top area) ----
        float board[] = {
            -0.55f, 0.50f, 0.0f,
             0.55f, 0.50f, 0.0f,
             0.55f, 0.85f, 0.0f,
            -0.55f, 0.50f, 0.0f,
             0.55f, 0.85f, 0.0f,
            -0.55f, 0.85f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, board, 6, 0.13f, 0.37f, 0.18f);

        // Board frame (brown border)
        float boardFrame[] = {
            -0.57f, 0.48f, 0.0f,
             0.57f, 0.48f, 0.0f,
             0.57f, 0.87f, 0.0f,
            -0.57f, 0.48f, 0.0f,
             0.57f, 0.87f, 0.0f,
            -0.57f, 0.87f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, boardFrame, 6, 0.45f, 0.28f, 0.10f);
        // Redraw board on top of frame
        drawShape(shaderProgram, VAO, VBO, board, 6, 0.13f, 0.37f, 0.18f);

        // ---- 5. TEACHER TABLE (front, brown) ----
        float teacherTable[] = {
            -0.35f, 0.20f, 0.0f,
             0.35f, 0.20f, 0.0f,
             0.35f, 0.30f, 0.0f,
            -0.35f, 0.20f, 0.0f,
             0.35f, 0.30f, 0.0f,
            -0.35f, 0.30f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, teacherTable, 6, 0.55f, 0.33f, 0.13f);

        // Teacher table legs
        float tLeg1[] = {
            -0.33f, 0.10f, 0.0f,
            -0.29f, 0.10f, 0.0f,
            -0.29f, 0.20f, 0.0f,
            -0.33f, 0.10f, 0.0f,
            -0.29f, 0.20f, 0.0f,
            -0.33f, 0.20f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, tLeg1, 6, 0.40f, 0.23f, 0.08f);

        float tLeg2[] = {
             0.29f, 0.10f, 0.0f,
             0.33f, 0.10f, 0.0f,
             0.33f, 0.20f, 0.0f,
             0.29f, 0.10f, 0.0f,
             0.33f, 0.20f, 0.0f,
             0.29f, 0.20f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, tLeg2, 6, 0.40f, 0.23f, 0.08f);

        // Teacher PC monitor on teacher table
        float tMonitor[] = {
            -0.07f, 0.30f, 0.0f,
             0.07f, 0.30f, 0.0f,
             0.07f, 0.44f, 0.0f,
            -0.07f, 0.30f, 0.0f,
             0.07f, 0.44f, 0.0f,
            -0.07f, 0.44f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, tMonitor, 6, 0.10f, 0.10f, 0.12f);
        // Screen (blue glow)
        float tScreen[] = {
            -0.055f, 0.315f, 0.0f,
             0.055f, 0.315f, 0.0f,
             0.055f, 0.425f, 0.0f,
            -0.055f, 0.315f, 0.0f,
             0.055f, 0.425f, 0.0f,
            -0.055f, 0.425f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, tScreen, 6, 0.20f, 0.50f, 0.90f);

        // =============================================
        // ---- 6. STUDENT DESKS + CHAIRS + PCs ----
        // 3 rows x 4 columns
        // =============================================

        // Row positions (y-base for table top)
        float rowY[] = { -0.20f, -0.50f, -0.80f };
        // Column positions (x-center of each desk group)
        float colX[] = { -0.75f, -0.30f, 0.15f, 0.60f };

        for (int row = 0; row < 3; row++) {
            float ty = rowY[row];       // table top y
            float tb = ty - 0.07f;      // table bottom y
            float legB = tb - 0.10f;    // leg bottom y
            float chairSeat = tb - 0.10f;
            float chairBack = chairSeat + 0.12f;
            float chairBot = chairSeat - 0.07f;

            for (int col = 0; col < 4; col++) {
                float cx = colX[col];   // desk center x
                float tw = 0.17f;       // half table width

                // --- TABLE TOP (brown) ---
                float tableTop[] = {
                    cx - tw, tb,   0.0f,
                    cx + tw, tb,   0.0f,
                    cx + tw, ty,   0.0f,
                    cx - tw, tb,   0.0f,
                    cx + tw, ty,   0.0f,
                    cx - tw, ty,   0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, tableTop, 6, 0.60f, 0.38f, 0.16f);

                // --- TABLE LEGS (darker brown) ---
                float legW = 0.015f;
                float leg1[] = {
                    cx - tw + 0.01f, legB, 0.0f,
                    cx - tw + 0.01f + legW, legB, 0.0f,
                    cx - tw + 0.01f + legW, tb, 0.0f,
                    cx - tw + 0.01f, legB, 0.0f,
                    cx - tw + 0.01f + legW, tb, 0.0f,
                    cx - tw + 0.01f, tb, 0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, leg1, 6, 0.38f, 0.22f, 0.07f);

                float leg2[] = {
                    cx + tw - 0.01f - legW, legB, 0.0f,
                    cx + tw - 0.01f,      legB, 0.0f,
                    cx + tw - 0.01f,      tb,   0.0f,
                    cx + tw - 0.01f - legW, legB, 0.0f,
                    cx + tw - 0.01f,      tb,   0.0f,
                    cx + tw - 0.01f - legW, tb,   0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, leg2, 6, 0.38f, 0.22f, 0.07f);

                // --- CHAIR SEAT (dark gray) ---
                float seatW = 0.10f;
                float seat[] = {
                    cx - seatW, chairBot,  0.0f,
                    cx + seatW, chairBot,  0.0f,
                    cx + seatW, chairSeat, 0.0f,
                    cx - seatW, chairBot,  0.0f,
                    cx + seatW, chairSeat, 0.0f,
                    cx - seatW, chairSeat, 0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, seat, 6, 0.30f, 0.30f, 0.35f);

                // --- CHAIR BACK ---
                float backW = 0.09f;
                float backH = 0.10f;
                float cback[] = {
                    cx - backW, chairSeat,       0.0f,
                    cx - backW + 0.018f, chairSeat, 0.0f,
                    cx - backW + 0.018f, chairSeat + backH, 0.0f,
                    cx - backW, chairSeat,       0.0f,
                    cx - backW + 0.018f, chairSeat + backH, 0.0f,
                    cx - backW, chairSeat + backH, 0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, cback, 6, 0.25f, 0.25f, 0.30f);

                float cback2[] = {
                    cx + backW - 0.018f, chairSeat,       0.0f,
                    cx + backW,        chairSeat,       0.0f,
                    cx + backW,        chairSeat + backH, 0.0f,
                    cx + backW - 0.018f, chairSeat,       0.0f,
                    cx + backW,        chairSeat + backH, 0.0f,
                    cx + backW - 0.018f, chairSeat + backH, 0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, cback2, 6, 0.25f, 0.25f, 0.30f);

                // Chair back horizontal bar
                float hbar[] = {
                    cx - backW, chairSeat + backH - 0.018f, 0.0f,
                    cx + backW, chairSeat + backH - 0.018f, 0.0f,
                    cx + backW, chairSeat + backH,         0.0f,
                    cx - backW, chairSeat + backH - 0.018f, 0.0f,
                    cx + backW, chairSeat + backH,         0.0f,
                    cx - backW, chairSeat + backH,         0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, hbar, 6, 0.25f, 0.25f, 0.30f);

                // --- PC MONITOR on desk ---
                float mw = 0.055f;
                float mh = 0.10f;
                float monBase = ty;
                float mon[] = {
                    cx - mw, monBase,    0.0f,
                    cx + mw, monBase,    0.0f,
                    cx + mw, monBase + mh, 0.0f,
                    cx - mw, monBase,    0.0f,
                    cx + mw, monBase + mh, 0.0f,
                    cx - mw, monBase + mh, 0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, mon, 6, 0.12f, 0.12f, 0.15f);

                // Screen glow (cyan/blue)
                float sw = 0.042f;
                float sh = 0.075f;
                float scr[] = {
                    cx - sw, monBase + 0.013f, 0.0f,
                    cx + sw, monBase + 0.013f, 0.0f,
                    cx + sw, monBase + 0.013f + sh, 0.0f,
                    cx - sw, monBase + 0.013f, 0.0f,
                    cx + sw, monBase + 0.013f + sh, 0.0f,
                    cx - sw, monBase + 0.013f + sh, 0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, scr, 6, 0.15f, 0.55f, 0.85f);

                // Monitor stand
                float standW = 0.012f;
                float standH = 0.04f;
                float stand[] = {
                    cx - standW, monBase - standH, 0.0f,
                    cx + standW, monBase - standH, 0.0f,
                    cx + standW, monBase,         0.0f,
                    cx - standW, monBase - standH, 0.0f,
                    cx + standW, monBase,         0.0f,
                    cx - standW, monBase,         0.0f,
                };
                drawShape(shaderProgram, VAO, VBO, stand, 6, 0.20f, 0.20f, 0.22f);
            }
        }

        // ---- 7. DOOR (right wall) ----
        float door[] = {
             0.72f, -0.95f, 0.0f,
             0.90f, -0.95f, 0.0f,
             0.90f, -0.10f, 0.0f,
             0.72f, -0.95f, 0.0f,
             0.90f, -0.10f, 0.0f,
             0.72f, -0.10f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, door, 6, 0.65f, 0.42f, 0.20f);

        // Door knob (small square)
        float knob[] = {
            0.73f, -0.54f, 0.0f,
            0.76f, -0.54f, 0.0f,
            0.76f, -0.50f, 0.0f,
            0.73f, -0.54f, 0.0f,
            0.76f, -0.50f, 0.0f,
            0.73f, -0.50f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, knob, 6, 0.90f, 0.80f, 0.10f);

        // ---- 8. WINDOW (left wall) ----
        float winFrame[] = {
            -0.92f, 0.10f, 0.0f,
            -0.70f, 0.10f, 0.0f,
            -0.70f, 0.42f, 0.0f,
            -0.92f, 0.10f, 0.0f,
            -0.70f, 0.42f, 0.0f,
            -0.92f, 0.42f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, winFrame, 6, 0.50f, 0.35f, 0.15f);

        float winGlass[] = {
            -0.905f, 0.115f, 0.0f,
            -0.715f, 0.115f, 0.0f,
            -0.715f, 0.405f, 0.0f,
            -0.905f, 0.115f, 0.0f,
            -0.715f, 0.405f, 0.0f,
            -0.905f, 0.405f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, winGlass, 6, 0.60f, 0.85f, 0.95f);

        // Window cross bar
        float winH[] = {
            -0.905f, 0.255f, 0.0f,
            -0.715f, 0.255f, 0.0f,
            -0.715f, 0.270f, 0.0f,
            -0.905f, 0.255f, 0.0f,
            -0.715f, 0.270f, 0.0f,
            -0.905f, 0.270f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, winH, 6, 0.50f, 0.35f, 0.15f);

        float winV[] = {
            -0.815f, 0.115f, 0.0f,
            -0.800f, 0.115f, 0.0f,
            -0.800f, 0.405f, 0.0f,
            -0.815f, 0.115f, 0.0f,
            -0.800f, 0.405f, 0.0f,
            -0.815f, 0.405f, 0.0f,
        };
        drawShape(shaderProgram, VAO, VBO, winV, 6, 0.50f, 0.35f, 0.15f);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}

// ============================================================
// drawShape: upload verts, set color uniform, draw triangles
// ============================================================
void drawShape(unsigned int shaderProgram, unsigned int VAO, unsigned int VBO,
    float* verts, int count, float r, float g, float b)
{
    int colorLoc = glGetUniformLocation(shaderProgram, "uColor");
    glUniform3f(colorLoc, r, g, b);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, count * 3 * sizeof(float), verts);
    glDrawArrays(GL_TRIANGLES, 0, count);
    glBindVertexArray(0);
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}