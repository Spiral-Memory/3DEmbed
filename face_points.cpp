#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <algorithm>
#include <vector>

// Vertex shader for points
const char *vertexShaderSource = R"glsl(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
out vec3 ourColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    ourColor = aColor;
}
)glsl";

// Fragment shader for points
const char *fragmentShaderSource = R"glsl(
#version 330 core
in vec3 ourColor;
out vec4 FragColor;

void main()
{
    float dist = length(gl_PointCoord - vec2(0.5));
    if(dist > 0.5) discard;
    FragColor = vec4(ourColor, 1.0);
}
)glsl";

// Vertex shader for lines
const char *lineVertexShaderSource = R"glsl(
#version 330 core
layout(location = 0) in vec3 aPos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)glsl";

// Fragment shader for lines
const char *lineFragmentShaderSource = R"glsl(
#version 330 core
out vec4 FragColor;
void main()
{
    FragColor = vec4(1.0, 1.0, 0.0, 1.0); // yellow lines
}
)glsl";

// Shader compiler
GLuint compileShader(GLenum type, const char *source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compilation error:\n"
                  << infoLog << std::endl;
    }
    return shader;
}

// 3D point with color
struct Point
{
    float x, y, z;
    float r, g, b;
};


int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    SDL_Window *window = SDL_CreateWindow("3D Face Points", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1200, 800, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_GLContext context = SDL_GL_CreateContext(window);

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    std::vector<Point> points = {
        {3.122443, 15.430913, 5.5146723, 1, 0, 0}, {3.4543374, 15.452851, 6.047774, 1, 0, 0}, {3.402715, 14.851722, 5.776669, 1, 0, 0}, {2.8322334, 15.124871, 6.0593295, 1, 0, 0}, {2.4062233, 14.372879, 5.148, 1, 0, 0}, {2.5067728, 15.474681, 4.69557, 0, 1, 0}, {2.5835288, 15.972144, 4.9559913, 0, 1, 0}, {3.147036, 15.71711, 4.7098475, 0, 1, 0}, {2.6927898, 14.339975, 4.686185, 0, 1, 0}, {2.714761, 15.616349, 4.2114134, 0, 1, 0}, {3.5396562, 13.774856, 4.978505, 0, 0, 1}, {3.5924346, 13.467845, 4.4449863, 0, 0, 1}, {3.8969135, 13.51127, 5.428962, 0, 0, 1}, {3.6481771, 13.078087, 4.982453, 0, 0, 1}, {3.1734028, 13.187743, 4.9110465, 0, 0, 1}, {4.8276944, 15.491402, 5.0982137, 1, 1, 0}, {4.603001, 15.751807, 5.5547123, 1, 1, 0}, {4.394741, 15.194863, 5.3542852, 1, 1, 0}, {4.6704125, 15.213437, 5.953021, 1, 1, 0}, {5.1170797, 15.020179, 5.5017347, 1, 1, 0}};

    int selectedIndex = 0;
    int k = 3;
    std::vector<int> nearestNeighbors;

    // Points VAO/VBO
    std::vector<float> vertices;
    for (auto &p : points)
    {
        vertices.push_back(p.x);
        vertices.push_back(p.y);
        vertices.push_back(p.z);
        vertices.push_back(p.r);
        vertices.push_back(p.g);
        vertices.push_back(p.b);
    }

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Line VAO/VBO and shader
    GLuint lineVAO, lineVBO;
    glGenVertexArrays(1, &lineVAO);
    glGenBuffers(1, &lineVBO);

    GLuint lineVertexShader = compileShader(GL_VERTEX_SHADER, lineVertexShaderSource);
    GLuint lineFragmentShader = compileShader(GL_FRAGMENT_SHADER, lineFragmentShaderSource);
    GLuint lineShaderProgram = glCreateProgram();
    glAttachShader(lineShaderProgram, lineVertexShader);
    glAttachShader(lineShaderProgram, lineFragmentShader);
    glLinkProgram(lineShaderProgram);
    glDeleteShader(lineVertexShader);
    glDeleteShader(lineFragmentShader);

    glm::vec3 center(3.5f, 14.5f, 5.0f);
    float radius = 15.0f, yaw = -90.0f, pitch = 0.0f, fov = 45.0f;
    SDL_Event event;
    bool running = true;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
            if (event.type == SDL_KEYDOWN)
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_LEFT:
                    yaw -= 2.0f;
                    break;
                case SDLK_RIGHT:
                    yaw += 2.0f;
                    break;
                case SDLK_UP:
                    pitch += 2.0f;
                    break;
                case SDLK_DOWN:
                    pitch -= 2.0f;
                    break;
                case SDLK_w:
                    radius -= 0.5f;
                    break;
                case SDLK_s:
                    radius += 0.5f;
                    break;
                case SDLK_q:
                    fov = std::max(1.0f, fov - 2.0f);
                    break;
                case SDLK_e:
                    fov = std::min(90.0f, fov + 2.0f);
                    break;
                case SDLK_TAB:
                    selectedIndex = (selectedIndex + 1) % points.size();
                    nearestNeighbors.clear();
                    std::vector<std::pair<float, int>> distances;
                    Point selected = points[selectedIndex];
                    for (int i = 0; i < points.size(); i++)
                    {
                        if (i == selectedIndex)
                            continue;
                        float dx = points[i].x - selected.x;
                        float dy = points[i].y - selected.y;
                        float dz = points[i].z - selected.z;
                        distances.push_back({sqrt(dx * dx + dy * dy + dz * dz), i});
                    }
                    std::sort(distances.begin(), distances.end());
                    for (int i = 0; i < k && i < distances.size(); i++)
                        nearestNeighbors.push_back(distances[i].second);
                    break;
                }
            }
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_RESIZED)
                glViewport(0, 0, event.window.data1, event.window.data2);
        }

        glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Update camera
        float yawRad = glm::radians(yaw), pitchRad = glm::radians(pitch);
        glm::vec3 cameraPos(center.x + radius * cos(pitchRad) * cos(yawRad), center.y + radius * sin(pitchRad), center.z + radius * cos(pitchRad) * sin(yawRad));
        glm::mat4 view = glm::lookAt(cameraPos, center, glm::vec3(0, 1, 0));
        glm::mat4 projection = glm::perspective(glm::radians(fov), 1200.0f / 800.0f, 0.1f, 100.0f);
        glm::mat4 model = glm::mat4(1.0f);

        // Draw points
        glUseProgram(shaderProgram);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, &model[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, &view[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, &projection[0][0]);
        glBindVertexArray(VAO);

        // Prepare updated vertex colors
        std::vector<float> updatedVertices = vertices;

        // Darken (or brighten) the currently selected point
        updatedVertices[selectedIndex * 6 + 3] *= 0.3f; // R
        updatedVertices[selectedIndex * 6 + 4] *= 0.3f; // G
        updatedVertices[selectedIndex * 6 + 5] *= 0.3f; // B

        // Upload updated data to GPU
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0,
                        updatedVertices.size() * sizeof(float),
                        updatedVertices.data());

        for (size_t i = 0; i < points.size(); i++)
        {
            glm::vec4 worldPos(points[i].x, points[i].y, points[i].z, 1.0f);
            float dist = glm::length(view * model * worldPos);
            glPointSize(glm::clamp(2.0f * 50.0f / dist, 5.0f, 100.0f));
            glDrawArrays(GL_POINTS, i, 1);
        }

        // Draw lines
        std::vector<float> lineVertices;
        Point selected = points[selectedIndex];
        for (auto n : nearestNeighbors)
        {
            lineVertices.push_back(selected.x);
            lineVertices.push_back(selected.y);
            lineVertices.push_back(selected.z);
            lineVertices.push_back(points[n].x);
            lineVertices.push_back(points[n].y);
            lineVertices.push_back(points[n].z);
        }
        glUseProgram(lineShaderProgram);
        glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "model"), 1, GL_FALSE, &model[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "view"), 1, GL_FALSE, &view[0][0]);
        glUniformMatrix4fv(glGetUniformLocation(lineShaderProgram, "projection"), 1, GL_FALSE, &projection[0][0]);
        glBindVertexArray(lineVAO);
        glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
        glBufferData(GL_ARRAY_BUFFER, lineVertices.size() * sizeof(float), lineVertices.data(), GL_DYNAMIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
        glEnableVertexAttribArray(0);
        glLineWidth(4.0f);
        glDrawArrays(GL_LINES, 0, lineVertices.size() / 3);

        
        SDL_GL_SwapWindow(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &lineVAO);
    glDeleteBuffers(1, &lineVBO);
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}