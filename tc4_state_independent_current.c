// TC-4: Current attribute, pointer/enable durumlarından etkilenmez
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <math.h>

static int approx(float a, float b){ return fabsf(a-b) < 1e-4f; }

int main(void){
    if(!glfwInit()){ fprintf(stderr,"GLFW init fail\n"); return 1; }
    // ES 2.0 bağlamı
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* w = glfwCreateWindow(320, 240, "TC-4", NULL, NULL);
    if(!w){ fprintf(stderr,"Window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint index = 2;
    glDisableVertexAttribArray(index);
    glVertexAttrib4f(index, 0.1f, 0.2f, 0.3f, 1.0f); // current attribute

    // VBO ayarla + pointer tanımla + enable et
    GLuint vbo=0; glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 256, NULL, GL_STATIC_DRAW);
    glVertexAttribPointer(index, 3, GL_FLOAT, GL_FALSE, 12, (const void*)0);
    glEnableVertexAttribArray(index);

    // Current attrib'u geri oku
    GLfloat vals[4] = {0};
    glGetVertexAttribfv(index, GL_CURRENT_VERTEX_ATTRIB, vals);
    printf("Okunan: {%.3f, %.3f, %.3f, %.3f}\n", vals[0],vals[1],vals[2],vals[3]);

    int pass = approx(vals[0],0.1f)&&approx(vals[1],0.2f)&&approx(vals[2],0.3f)&&approx(vals[3],1.0f);
    printf("TC-4 RESULT: %s\n", pass ? "PASS" : "FAIL");

    glDeleteBuffers(1,&vbo);
    glfwDestroyWindow(w);
    glfwTerminate();
    return 0;
}
