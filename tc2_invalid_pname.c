// TC-2: glGetVertexAttribfv için yanlış pname → GL_INVALID_ENUM
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void){
    if(!glfwInit()){ fprintf(stderr,"GLFW init fail\n"); return 1; }
    // ES 2.0 bağlamı
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* w = glfwCreateWindow(320, 240, "TC-2", NULL, NULL);
    if(!w){ fprintf(stderr,"Window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLfloat vals[4] = {0};
    // Bilerek yanlış pname: GL_CURRENT_VERTEX_ATTRIB dışında bir şey istiyoruz
    glGetVertexAttribfv(0, GL_VERTEX_ATTRIB_ARRAY_SIZE, vals);

    GLenum err = glGetError();
    printf("glGetError: 0x%X (beklenen: 0x500 = GL_INVALID_ENUM)\n", err);

    glfwDestroyWindow(w);
    glfwTerminate();
    return 0;
}
