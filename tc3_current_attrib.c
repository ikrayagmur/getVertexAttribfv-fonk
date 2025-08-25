// TC-3: Dizi kapalıyken current attribute'u ayarla ve GL_CURRENT_VERTEX_ATTRIB olarak geri oku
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

    GLFWwindow* w = glfwCreateWindow(320, 240, "TC-3", NULL, NULL);
    if(!w){ fprintf(stderr,"Window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint index = 1;
    glDisableVertexAttribArray(index);                 // dizi kapalı
    glVertexAttrib4f(index, 0.2f, 0.4f, 0.6f, 1.0f);   // current attribute ata

    GLfloat vals[4] = {0};
    glGetVertexAttribfv(index, GL_CURRENT_VERTEX_ATTRIB, vals); // geri oku
    printf("Okunan: {%.3f, %.3f, %.3f, %.3f}\n", vals[0],vals[1],vals[2],vals[3]);

    int pass = approx(vals[0],0.2f)&&approx(vals[1],0.4f)&&approx(vals[2],0.6f)&&approx(vals[3],1.0f);
    printf("TC-3 RESULT: %s\n", pass ? "PASS" : "FAIL");

    glfwDestroyWindow(w);
    glfwTerminate();
    return 0;
}
