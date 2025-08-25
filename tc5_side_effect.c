// TC-5: glGetVertexAttribfv salt-okunur; iv durumları değişmemeli
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

static void read_iv(GLuint idx, GLint* en, GLint* sz, GLint* ty, GLint* norm, GLint* stride, GLint* buf){
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_ENABLED, en);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_SIZE, sz);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_TYPE, ty);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, norm);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_STRIDE, stride);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, buf);
}

int main(void){
    if(!glfwInit()){ fprintf(stderr,"GLFW init fail\n"); return 1; }
    // ES 2.0 bağlamı
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* w = glfwCreateWindow(320, 240, "TC-5", NULL, NULL);
    if(!w){ fprintf(stderr,"Window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint idx = 0;

    // VBO + attribute 0 ayarı
    GLuint vbo=0; glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 1024, NULL, GL_STATIC_DRAW);
    glVertexAttribPointer(idx, 3, GL_FLOAT, GL_FALSE, 12, (const void*)0);
    glEnableVertexAttribArray(idx);

    // Önce: iv durumlarını kaydet
    GLint en1,sz1,ty1,norm1,str1,buf1;
    read_iv(idx,&en1,&sz1,&ty1,&norm1,&str1,&buf1);

    // glGetVertexAttribfv çağrısı (salt-okuma)
    GLfloat fv[4]={0};
    glGetVertexAttribfv(idx, GL_CURRENT_VERTEX_ATTRIB, fv);

    // Sonra: iv durumlarını tekrar oku
    GLint en2,sz2,ty2,norm2,str2,buf2;
    read_iv(idx,&en2,&sz2,&ty2,&norm2,&str2,&buf2);

    int same = (en1==en2 && sz1==sz2 && ty1==ty2 && norm1==norm2 && str1==str2 && buf1==buf2);
    printf("TC-5 RESULT: %s (iv durumlari %s)\n", same ? "PASS" : "FAIL", same?"degismedi":"DEGISTI!");

    glDeleteBuffers(1,&vbo);
    glfwDestroyWindow(w);
    glfwTerminate();
    return 0;
}
