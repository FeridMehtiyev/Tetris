#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifndef FIQURLAR
#define FIQURLAR
#define Kvadrat 0
#define DuzXettY 1
#define DuzXettX 2
#define LNormal 3
#define LSagaEyri 4
#define LAsagiEyri 5
#define LSolaEyri 6
#define TersL 7
#define TersLSagaEyri 8
#define TersLAsagiEyri 9
#define TersLSolaEyri 10
#define TNormal 11
#define TSagaEyri 12
#define TAsagiEyri 13
#define TSolaEyri 14
#define ZNormal 15
#define ZSagaEyri 16
#define TersZNormal 17
#define TersZSagaEyri 18
#define Bomb 19
#endif


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

const char* vertexShaderSource = "#version 330 core\n"
    "layout(location = 0) in vec3 aPos;\n"
    "uniform mat4 transformer;"
    "void main() {\n"
    "    gl_Position = vec4(vec4(aPos, 1.0f)*transformer);\n"
    "}\0";

const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 reng;"
    "void main() {\n"
    "    FragColor = reng;\n"
    "}\0";


const float transformator[4][4] = {
		0.002f,0.0f,0.0f,-1.0f,
		0.0f,0.002f,0.0f,-1.0f,
		0.0f,0.0f,0.0f,0.0f,
		0.0f,0.0f,0.0f,1.0f
};

typedef enum rengler
{
    ag,qirmizi,yasil,mavi,sari,narinci,pink,gold,qara,def
}rengler;

typedef struct kvadrat
{
    int x,y;
    unsigned int VertexArray;
    unsigned int VertexBuffer;
    unsigned int ShaderProgram;
    float reng[4];
    int iscolored;
}kvadrat;


void kvadratYarat(int y, int x, int en,int uz, kvadrat* kvadrat1)
{
    kvadrat1->x=x;
    kvadrat1->y=y;
    en--;
    uz--;
    kvadrat1->reng[0]=0.439f;
    kvadrat1->reng[1]=0.502f;
    kvadrat1->reng[2]=0.565f;
    kvadrat1->reng[3]=1.0f;
    kvadrat1->iscolored=0;
    float y1=(float)y,x1=(float)x;
    float vertices[] = {     
        x1, y1, 0.0f, // solas kunc
        x1+en, y1, 0.0f, // sagas kunc
        x1+en,  y1+uz, 0.0f, // sagyux kuc

        x1, y1, 0.0f, // solas kunc
        x1+en,  y1+uz, 0.0f, // sagyux kunc
        x1,  y1+uz, 0.0f  // solyux kunc
    };
    //bufferler
    glGenVertexArrays(1, &kvadrat1->VertexArray);
    glGenBuffers(1, &kvadrat1->VertexBuffer);
    glBindVertexArray(kvadrat1->VertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, kvadrat1->VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //shaderler
    unsigned int vertexShader,fragmentShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    int success;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) 
    {
        char infoLog[512];
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        printf("ERROR: Vertex Shader Compilation Failed\n%s\n", infoLog);
    }

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) 
    {
        char infoLog[512];
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        printf("ERROR: Fragment Shader Compilation Failed\n%s\n", infoLog);
    }

    kvadrat1->ShaderProgram = glCreateProgram();
    glAttachShader(kvadrat1->ShaderProgram, vertexShader);
    glAttachShader(kvadrat1->ShaderProgram, fragmentShader);
    glLinkProgram(kvadrat1->ShaderProgram);
    glGetProgramiv(kvadrat1->ShaderProgram, GL_LINK_STATUS, &success);
    if (!success) 
    {
        char infoLog[512];
        glGetProgramInfoLog(kvadrat1->ShaderProgram, 512, NULL, infoLog);
        printf("ERROR: Shader Program Linking Failed\n%s\n", infoLog);
    }


    glUseProgram(kvadrat1->ShaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glUniformMatrix4fv(glGetUniformLocation(kvadrat1->ShaderProgram,"transformer"),1,GL_FALSE,(const float*)transformator);
}

void kvadratDraw(kvadrat* kvadrat1)
{
    glBindVertexArray(kvadrat1->VertexArray);
    glUseProgram(kvadrat1->ShaderProgram);
    glUniform4f(glGetUniformLocation(kvadrat1->ShaderProgram,"reng"),kvadrat1->reng[0],kvadrat1->reng[1],kvadrat1->reng[2],kvadrat1->reng[3]);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void kvadratRengle(rengler reng1, kvadrat* kvadrat1)
{
    kvadrat1->iscolored=1;
    switch (reng1)
    {
    case ag:
        kvadrat1->reng[0]=1.0f;
        kvadrat1->reng[1]=1.0f;
        kvadrat1->reng[2]=1.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case qirmizi:
        kvadrat1->reng[0]=1.0f;
        kvadrat1->reng[1]=0.0f;
        kvadrat1->reng[2]=0.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case yasil:
        kvadrat1->reng[0]=0.0f;
        kvadrat1->reng[1]=1.0f;
        kvadrat1->reng[2]=0.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case mavi:
        kvadrat1->reng[0]=0.0f;
        kvadrat1->reng[1]=0.0f;
        kvadrat1->reng[2]=1.0f;
        kvadrat1->reng[3]=1.0f;  
        break;
    case sari:
        kvadrat1->reng[0]=1.0f;
        kvadrat1->reng[1]=1.0f;
        kvadrat1->reng[2]=0.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case narinci:
        kvadrat1->reng[0]=1.0f;
        kvadrat1->reng[1]=0.647f;
        kvadrat1->reng[2]=0.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case pink:
        kvadrat1->reng[0]=1.0f;
        kvadrat1->reng[1]=0.753f;
        kvadrat1->reng[2]=0.796f;
        kvadrat1->reng[3]=1.0f;
        break;
    case gold:
        kvadrat1->reng[0]=1.0f;
        kvadrat1->reng[1]=0.843f;
        kvadrat1->reng[2]=0.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case qara:
        kvadrat1->reng[0]=0.0f;
        kvadrat1->reng[1]=0.0f;
        kvadrat1->reng[2]=0.0f;
        kvadrat1->reng[3]=1.0f;
        break;
    case def:
        kvadrat1->reng[0]=0.439f;
        kvadrat1->reng[1]=0.502f;
        kvadrat1->reng[2]=0.565f;
        kvadrat1->reng[3]=1.0f;
        kvadrat1->iscolored=0;
        break;
    default:
        break;
    }
}

// fiqurlar:
// Anar
int CreateLUp(int x, int y, kvadrat** kvadratlar)
{
    if (x >= 0 && y >= 0 && y + 2 < 20 && x + 1 < 10 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y + 1][x].iscolored && !kvadratlar[y + 2][x].iscolored &&  !kvadratlar[y + 2][x + 1].iscolored)
    {
        kvadratRengle(qirmizi,&kvadratlar[y][x]);
        kvadratRengle(qirmizi,&kvadratlar[y + 1][x]);
        kvadratRengle(qirmizi,&kvadratlar[y + 2][x]);
        kvadratRengle(qirmizi,&kvadratlar[y + 2][x + 1]);
        return 1;
    }
    return 0;

    /* To create:

    #
    #
    # #

    */
}
void DeleteLUp(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y + 1][x]);
    kvadratRengle(def,&kvadratlar[y + 2][x]);
    kvadratRengle(def,&kvadratlar[y + 2][x + 1]);
}
int CreateLRight(int x, int y, kvadrat** kvadratlar)
{
    if (x >= 0 && y >= 0 && x + 2 < 10 && y + 1 < 20 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y][x + 1].iscolored && !kvadratlar[y][x + 2].iscolored &&  !kvadratlar[y + 1][x].iscolored)
    {
        kvadratRengle(qirmizi,&kvadratlar[y][x]);
        kvadratRengle(qirmizi,&kvadratlar[y][x + 1]);
        kvadratRengle(qirmizi,&kvadratlar[y][x + 2]);
        kvadratRengle(qirmizi,&kvadratlar[y + 1][x]);
        return 1;
    }
    return 0;

    /* To create:

    # # #
    #

    */
}
void DeleteLRight(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x + 1]);
    kvadratRengle(def,&kvadratlar[y][x + 2]);
    kvadratRengle(def,&kvadratlar[y + 1][x]);
}
int CreateLDown(int x, int y, kvadrat** kvadratlar)
{
    if (x >= 0 && y >= 0 && y + 2 < 20 && x + 1 < 10 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y][x + 1].iscolored && !kvadratlar[y + 1][x + 1].iscolored && !kvadratlar[y + 2][x + 1].iscolored)
    {
        kvadratRengle(qirmizi,&kvadratlar[y][x]);
        kvadratRengle(qirmizi,&kvadratlar[y][x + 1]);
        kvadratRengle(qirmizi,&kvadratlar[y + 1][x + 1]);
        kvadratRengle(qirmizi,&kvadratlar[y + 2][x + 1]);
        return 1;
    }
    return 0;

    /* To create:

    # #
      #
      #

    */
}
void DeleteLDown(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x + 1]);
    kvadratRengle(def,&kvadratlar[y + 1][x + 1]);
    kvadratRengle(def,&kvadratlar[y + 2][x + 1]);
}
int CreateLLeft(int x, int y, kvadrat** kvadratlar)
{
    if(x-1>=0 && x+1<10 && y+1<20 && y>=0 && !kvadratlar[y][x+1].iscolored && !kvadratlar[y+1][x-1].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x+1].iscolored)
    {
        kvadratRengle(qirmizi,&kvadratlar[y][x+1]);
        kvadratRengle(qirmizi,&kvadratlar[y+1][x-1]);
        kvadratRengle(qirmizi,&kvadratlar[y+1][x]);
        kvadratRengle(qirmizi,&kvadratlar[y+1][x+1]);
        return 1;
    }
    return 0;

    /* To create:

        #
    # # #

    x, y refers to left-most block
    */
}
void DeleteLLeft(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x+1]);
    kvadratRengle(def,&kvadratlar[y+1][x-1]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x+1]);
}
int CreateJUp(int x, int y, kvadrat** kvadratlar)
{
    if (x - 1 >= 0 && y >= 0 && y + 2 < 20 && x < 10 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y + 1][x].iscolored && !kvadratlar[y + 2][x].iscolored &&  !kvadratlar[y + 2][x - 1].iscolored)
    {
        kvadratRengle(narinci,&kvadratlar[y][x]);
        kvadratRengle(narinci,&kvadratlar[y + 1][x]);
        kvadratRengle(narinci,&kvadratlar[y + 2][x]);
        kvadratRengle(narinci,&kvadratlar[y + 2][x - 1]);
        return 1;
    }
    return 0;

    /* To create:

      #
      #
    # #

    x, y refers to top block
    */
}
void DeleteJUp(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y + 1][x]);
    kvadratRengle(def,&kvadratlar[y + 2][x]);
    kvadratRengle(def,&kvadratlar[y + 2][x - 1]);
}
int CreateJRight(int x, int y, kvadrat** kvadratlar)
{
    if (x >= 0 && y >= 0 && x + 2 < 10 && y + 1 < 20 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y + 1][x].iscolored && !kvadratlar[y + 1][x + 1].iscolored &&  !kvadratlar[y + 1][x + 2].iscolored)
    {
        kvadratRengle(narinci,&kvadratlar[y][x]);
        kvadratRengle(narinci,&kvadratlar[y + 1][x]);
        kvadratRengle(narinci,&kvadratlar[y + 1][x + 1]);
        kvadratRengle(narinci,&kvadratlar[y + 1][x + 2]);
        return 1;
    }
    return 0;

    /* To create:

    #
    # # #


    */
}
void DeleteJRight(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y + 1][x]);
    kvadratRengle(def,&kvadratlar[y + 1][x + 1]);
    kvadratRengle(def,&kvadratlar[y + 1][x + 2]);
}
int CreateJDown(int x, int y, kvadrat** kvadratlar)
{
    if (x >= 0 && y >= 0 && x + 1 < 10 && y + 2 < 20 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y][x + 1].iscolored && !kvadratlar[y + 1][x].iscolored &&  !kvadratlar[y + 2][x].iscolored)
    {
        kvadratRengle(narinci,&kvadratlar[y][x]);
        kvadratRengle(narinci,&kvadratlar[y][x + 1]);
        kvadratRengle(narinci,&kvadratlar[y + 1][x]);
        kvadratRengle(narinci,&kvadratlar[y + 2][x]);
        return 1;
    }
    return 0;

    /* To create:

    # #
    #
    #

    */
}
void DeleteJDown(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x + 1]);
    kvadratRengle(def,&kvadratlar[y + 1][x]);
    kvadratRengle(def,&kvadratlar[y + 2][x]);
}
int CreateJLeft(int x, int y, kvadrat** kvadratlar)
{
    if (x >= 0 && y >= 0 && x + 2 < 10 && y + 1 < 20 && !kvadratlar[y][x].iscolored &&  !kvadratlar[y][x + 1].iscolored && !kvadratlar[y][x + 2].iscolored &&  !kvadratlar[y + 1][x + 2].iscolored)
    {
        kvadratRengle(narinci,&kvadratlar[y][x]);
        kvadratRengle(narinci,&kvadratlar[y][x + 1]);
        kvadratRengle(narinci,&kvadratlar[y][x + 2]);
        kvadratRengle(narinci,&kvadratlar[y + 1][x + 2]);
        return 1;
    }
    return 0;

    /* To create:

    # # #
        #


    */
}
void DeleteJLeft(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x + 1]);
    kvadratRengle(def,&kvadratlar[y][x + 2]);
    kvadratRengle(def,&kvadratlar[y + 1][x + 2]);
}
// Anar Bitdi

// Ildirim
int kvadratiqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=0 && x<=8 && y>=0 && y<=18 && !kvadratlar[y][x].iscolored && !kvadratlar[y][x+1].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x+1].iscolored)
    {
        kvadratRengle(sari,&kvadratlar[y][x]);
        kvadratRengle(sari,&kvadratlar[y][x+1]);
        kvadratRengle(sari,&kvadratlar[y+1][x]);
        kvadratRengle(sari,&kvadratlar[y+1][x+1]);
        return 1;
    }
    return 0;
}
void kvadratisil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x+1]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x+1]);
}
int duzbucagiqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=0 && x<=6 && y>=0 && y<=19 && !kvadratlar[y][x].iscolored && !kvadratlar[y][x+1].iscolored && !kvadratlar[y][x+2].iscolored && !kvadratlar[y][x+3].iscolored)
    {
        kvadratRengle(pink,&kvadratlar[y][x]);
        kvadratRengle(pink,&kvadratlar[y][x+1]);
        kvadratRengle(pink,&kvadratlar[y][x+2]);
        kvadratRengle(pink,&kvadratlar[y][x+3]);
        return 1;
    }
    return 0;
}
void duzbucagisil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x+1]);
    kvadratRengle(def,&kvadratlar[y][x+2]);
    kvadratRengle(def,&kvadratlar[y][x+3]);

}
int sagduzbucagiqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=0 && x<=9 && y>=0 && y<=16 && !kvadratlar[y][x].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+2][x].iscolored && !kvadratlar[y+3][x].iscolored)
    {
        kvadratRengle(pink,&kvadratlar[y][x]);
        kvadratRengle(pink,&kvadratlar[y+1][x]);
        kvadratRengle(pink,&kvadratlar[y+2][x]);
        kvadratRengle(pink,&kvadratlar[y+3][x]);
        return 1;
    }
    return 0;
}
void sagduzbucagisil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+2][x]);
    kvadratRengle(def,&kvadratlar[y+3][x]);
}
int solduzbucagiqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=3 && x<=9 && y>=0 && y<=19 && !kvadratlar[y][x].iscolored && !kvadratlar[y][x-1].iscolored && !kvadratlar[y][x-2].iscolored && !kvadratlar[y][x-3].iscolored)
    {
        kvadratRengle(pink,&kvadratlar[y][x]);
        kvadratRengle(pink,&kvadratlar[y][x-1]);
        kvadratRengle(pink,&kvadratlar[y][x-2]);
        kvadratRengle(pink,&kvadratlar[y][x-3]);
        return 1;
    }
    return 0;
}
void solduzbucagisil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x-1]);
    kvadratRengle(def,&kvadratlar[y][x-2]);
    kvadratRengle(def,&kvadratlar[y][x-3]);
}
int tnormalqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=1 && x<=8 && y>=0 && y<=18 && !kvadratlar[y][x].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x-1].iscolored && !kvadratlar[y+1][x+1].iscolored)
    {
        kvadratRengle(yasil,&kvadratlar[y][x]);
        kvadratRengle(yasil,&kvadratlar[y+1][x]);
        kvadratRengle(yasil,&kvadratlar[y+1][x+1]);
        kvadratRengle(yasil,&kvadratlar[y+1][x-1]);
        return 1;
    }
    return 0;
}
void tnormalsil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x+1]);
    kvadratRengle(def,&kvadratlar[y+1][x-1]);
}
int tsagaqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=0 && x<=8 && y>=0 && y<=17 && !kvadratlar[y][x].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x+1].iscolored && !kvadratlar[y+2][x].iscolored)
    {
        kvadratRengle(yasil,&kvadratlar[y][x]);
        kvadratRengle(yasil,&kvadratlar[y+1][x]);
        kvadratRengle(yasil,&kvadratlar[y+1][x+1]);
        kvadratRengle(yasil,&kvadratlar[y+2][x]);
        return 1;
    }
    return 0;
}
void tsagasil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x+1]);
    kvadratRengle(def,&kvadratlar[y+2][x]);
}
int tasagiqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=1 && x<=8 && y>=0 && y<=18 && !kvadratlar[y][x].iscolored && !kvadratlar[y][x-1].iscolored && !kvadratlar[y][x+1].iscolored && !kvadratlar[y+1][x].iscolored)
    {
        kvadratRengle(yasil,&kvadratlar[y][x]);
        kvadratRengle(yasil,&kvadratlar[y][x+1]);
        kvadratRengle(yasil,&kvadratlar[y][x-1]);
        kvadratRengle(yasil,&kvadratlar[y+1][x]);
        return 1;
    }
    return 0;
}
void tasagisil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x+1]);
    kvadratRengle(def,&kvadratlar[y][x-1]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
}
int tsolaqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=1 && x<=9 && y>=0 && y<=17 && !kvadratlar[y][x].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+2][x].iscolored && !kvadratlar[y+1][x-1].iscolored)
    {
        kvadratRengle(yasil,&kvadratlar[y][x]);
        kvadratRengle(yasil,&kvadratlar[y+1][x]);
        kvadratRengle(yasil,&kvadratlar[y+2][x]);
        kvadratRengle(yasil,&kvadratlar[y+1][x-1]);
        return 1;
    }
    return 0;
}
void tsolasil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+2][x]);
    kvadratRengle(def,&kvadratlar[y+1][x-1]);
}

// Ildirim bitti

// bne
int Zqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=0 && y>=0 && x+2<10 && y+1<20 && !kvadratlar[y][x].iscolored && !kvadratlar[y][x+1].iscolored && !kvadratlar[y+1][x+1].iscolored && !kvadratlar[y+1][x+2].iscolored)
    {
        kvadratRengle(mavi,&kvadratlar[y][x]);
        kvadratRengle(mavi,&kvadratlar[y][x+1]);
        kvadratRengle(mavi,&kvadratlar[y+1][x+1]);
        kvadratRengle(mavi,&kvadratlar[y+1][x+2]);
        return 1;
    }
    return 0;
}
void Zsil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x+1]);
    kvadratRengle(def,&kvadratlar[y+1][x+1]);
    kvadratRengle(def,&kvadratlar[y+1][x+2]);
}
int sagaZqur(int x, int y, kvadrat** kvadratlar)
{
    if(x<10 && x-1>=0 && y>=0 && y+2<20 && !kvadratlar[y][x].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x-1].iscolored && !kvadratlar[y+2][x-1].iscolored)
    {
        kvadratRengle(mavi,&kvadratlar[y][x]);
        kvadratRengle(mavi,&kvadratlar[y+1][x]);
        kvadratRengle(mavi,&kvadratlar[y+1][x-1]);
        kvadratRengle(mavi,&kvadratlar[y+2][x-1]);
        return 1;
    }
    return 0;
}
void sagaZsil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x-1]);
    kvadratRengle(def,&kvadratlar[y+2][x-1]);
}
int tersZqur(int x, int y, kvadrat** kvadratlar)
{
    if(x-1>=0 && x+1<10 && y>=0 && y+1<20 && !kvadratlar[y][x].iscolored && !kvadratlar[y][x+1].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x-1].iscolored)
    {
        kvadratRengle(gold,&kvadratlar[y][x]);
        kvadratRengle(gold,&kvadratlar[y][x+1]);
        kvadratRengle(gold,&kvadratlar[y+1][x]);
        kvadratRengle(gold,&kvadratlar[y+1][x-1]);
        return 1;
    }
    return 0;
}
void tersZsil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y][x+1]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x-1]);
}
int sagatersZqur(int x, int y, kvadrat** kvadratlar)
{
    if(x>=0 && x+1<10 && y>=0 && y+2<20 && !kvadratlar[y][x].iscolored && !kvadratlar[y+1][x].iscolored && !kvadratlar[y+1][x+1].iscolored && !kvadratlar[y+2][x+1].iscolored)
    {
        kvadratRengle(gold,&kvadratlar[y][x]);
        kvadratRengle(gold,&kvadratlar[y+1][x]);
        kvadratRengle(gold,&kvadratlar[y+1][x+1]);
        kvadratRengle(gold,&kvadratlar[y+2][x+1]);
        return 1;
    }
    return 0;
}
void sagatersZsil(int x, int y, kvadrat** kvadratlar)
{
    kvadratRengle(def,&kvadratlar[y][x]);
    kvadratRengle(def,&kvadratlar[y+1][x]);
    kvadratRengle(def,&kvadratlar[y+1][x+1]);
    kvadratRengle(def,&kvadratlar[y+2][x+1]);
}

int FiqurYarat(int FiqurNomre,int x, int y, kvadrat** kvadratlar)
{
    switch (FiqurNomre)
    {
    case Kvadrat:
        return kvadratiqur(x,y,kvadratlar);
    case DuzXettY:
        return duzbucagiqur(x,y,kvadratlar);
    case DuzXettX:
        return sagduzbucagiqur(x,y,kvadratlar);
    case LNormal:
        return CreateLUp(x,y,kvadratlar);
    case LSagaEyri:
        return CreateLRight(x,y,kvadratlar);
    case LAsagiEyri:
        return CreateLDown(x,y,kvadratlar);
    case LSolaEyri:
        return CreateLLeft(x,y,kvadratlar);
    case TersL:
        return CreateJUp(x,y,kvadratlar);
    case TersLSagaEyri:
        return CreateJRight(x,y,kvadratlar);
    case TersLAsagiEyri:
        return CreateJDown(x,y,kvadratlar);
    case TersLSolaEyri:
        return CreateJLeft(x,y,kvadratlar);
    case TNormal:
        return tnormalqur(x,y,kvadratlar);
    case TSagaEyri:
        return tsagaqur(x,y,kvadratlar);
    case TAsagiEyri:
        return tasagiqur(x,y,kvadratlar);
    case TSolaEyri:
        return tsolaqur(x,y,kvadratlar);
    case ZNormal:
        return Zqur(x,y,kvadratlar);
    case ZSagaEyri:
        return sagaZqur(x,y,kvadratlar);
    case TersZNormal:
        return tersZqur(x,y,kvadratlar);
    case TersZSagaEyri:
        return sagatersZqur(x,y,kvadratlar);
    case Bomb:
        if(kvadratlar[y][x].iscolored) return 0;
        kvadratRengle(ag,&kvadratlar[y][x]);
        return 1;
    default:
        printf("olmayan index %d",FiqurNomre);
        break;
    }
}
void FiqurSil(int FiqurNomre, int x, int y, kvadrat** kvadratlar)
{
    switch (FiqurNomre)
    {
    case Kvadrat:
        return kvadratisil(x,y,kvadratlar);
    case DuzXettY:
        return duzbucagisil(x,y,kvadratlar);
    case DuzXettX:
        return sagduzbucagisil(x,y,kvadratlar);
    case LNormal:
        return DeleteLUp(x,y,kvadratlar);
    case LSagaEyri:
        return DeleteLRight(x,y,kvadratlar);
    case LAsagiEyri:
        return DeleteLDown(x,y,kvadratlar);
    case LSolaEyri:
        return DeleteLLeft(x,y,kvadratlar);
    case TersL:
        return DeleteJUp(x,y,kvadratlar);
    case TersLSagaEyri:
        return DeleteJRight(x,y,kvadratlar);
    case TersLAsagiEyri:
        return DeleteJDown(x,y,kvadratlar);
    case TersLSolaEyri:
        return DeleteJLeft(x,y,kvadratlar);
    case TNormal:
        return tnormalsil(x,y,kvadratlar);
    case TSagaEyri:
        return tsagasil(x,y,kvadratlar);
    case TAsagiEyri:
        return tasagisil(x,y,kvadratlar);
    case TSolaEyri:
        return tsolasil(x,y,kvadratlar);
    case ZNormal:
        return Zsil(x,y,kvadratlar);
    case ZSagaEyri:
        return sagaZsil(x,y,kvadratlar);
    case TersZNormal:
        return tersZsil(x,y,kvadratlar);
    case TersZSagaEyri:
        return sagatersZsil(x,y,kvadratlar);
    case Bomb:
        kvadratRengle(def,&kvadratlar[y][x]);
        break;
    default:
        printf("olmayan index %d",FiqurNomre);
        break;
    }
}
int Rotate(int FiqurNomre)
{
    if(FiqurNomre==0) return 0;
    else if(FiqurNomre==2 || FiqurNomre==16 || FiqurNomre==18) return FiqurNomre-1;
    else if(FiqurNomre==6 || FiqurNomre==10 || FiqurNomre==14) return FiqurNomre-3;
    else if(FiqurNomre==19) return 19;
    else return FiqurNomre+1;
}

void yoxla(kvadrat** kvadratlar)
{
    int i,j;
    for(i=0;i<20;i++)
    {
        for(j=0;j<10;j++)
        {
            if(!kvadratlar[i][j].iscolored) break;
        }
        if(j==10)
        {
            for(int k=i;k>0;k--)
            {
                for(int k1=0;k1<10;k1++)
                {
                    kvadratlar[k][k1].reng[0]=kvadratlar[k-1][k1].reng[0];
                    kvadratlar[k][k1].reng[1]=kvadratlar[k-1][k1].reng[1];
                    kvadratlar[k][k1].reng[2]=kvadratlar[k-1][k1].reng[2];
                    kvadratlar[k][k1].reng[3]=kvadratlar[k-1][k1].reng[3];
                    kvadratlar[k][k1].iscolored=kvadratlar[k-1][k1].iscolored;
                }
            }
            for(j=0;j<10;j++) kvadratRengle(def,&kvadratlar[0][j]);
        }
    }
}

int main() 
{
    // olculer 400-800
    // grafiklerle bagli seyler
    if (!glfwInit())
    {
        printf("Failed to initialize GLFW\n");
        return -1;
    }
    GLFWwindow* window = glfwCreateWindow(1000, 1000, "Red Square", NULL, NULL);
    if (!window) 
    {
        printf("Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) 
    {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    kvadrat** kvadratlar=(kvadrat**)malloc(sizeof(kvadrat*)*20);
    for(int i=0;i<20;i++) kvadratlar[i]=(kvadrat*)malloc(sizeof(kvadrat)*10);

    //oyun ekranindaki kvadratlarin duseceyi boyuk qutu
    kvadrat CerciveCol,CerciveIc, SagCerciveCol,SagCerciveIc;
    kvadratYarat(509,590,225,224,&SagCerciveCol);
    kvadratYarat(518,600,205,204,&SagCerciveIc);
    kvadratYarat(40,90,442,864,&CerciveCol);
    kvadratYarat(50,100,422,844,&CerciveIc);
    kvadratRengle(gold,&CerciveCol);
    kvadratRengle(qara,&CerciveIc);
    kvadratRengle(gold,&SagCerciveCol);
    kvadratRengle(qara,&SagCerciveIc);

    //kvadratlar:
    for(int i=852,indexi=0;i>=50;i-=40,indexi++)
    {
        for(int j=102,indexj=0;j<522;j+=40,indexj++)
        {
            kvadratYarat(i,j,40,40,&kvadratlar[indexi][indexj]);
            j+=2;
        }
        i-=2;
    }
   
    kvadrat** SagCercive=(kvadrat**)malloc(sizeof(kvadrat*)*5);
    for(int i=0;i<5;i++) SagCercive[i]=(kvadrat*)malloc(sizeof(kvadrat)*5);
    for(int i=680,indexi=0;i>500;i-=40,indexi++)
    {
        for(int j=602,indexj=0;j<780;j+=40,indexj++)
        {
            kvadratYarat(i,j,40,40,&SagCercive[indexi][indexj]);
        }
    }

    int Fiqurvarmi=0,fiqurindex=-1,x=4,y=0,bolme=2,evv;
    clock_t start=clock();
    srand(time(0));
    evv=rand()%19;
    while (!glfwWindowShouldClose(window)) 
    {
        glClear(GL_COLOR_BUFFER_BIT);
        kvadratDraw(&CerciveCol);
        kvadratDraw(&CerciveIc);
        kvadratDraw(&SagCerciveCol);
        kvadratDraw(&SagCerciveIc);

        for(int i=0;i<5;i++) for(int j=0;j<5;j++) kvadratDraw(&SagCercive[i][j]);

        for(int i=0;i<20;i++)
        {
            for(int j=0;j<10;j++)
            {
                kvadratDraw(&kvadratlar[i][j]);
            }
        }

        if(clock()>start+CLOCKS_PER_SEC/bolme)
        {
            if(Fiqurvarmi==0)
            {
                srand(time(0));
                fiqurindex=evv;
                evv=rand()%20;
                if(fiqurindex!=1) FiqurSil(fiqurindex,2,1,SagCercive);
                else FiqurSil(fiqurindex,1,1,SagCercive);
                if(evv!=1) FiqurYarat(evv,2,1,SagCercive);
                else FiqurYarat(evv,1,1,SagCercive);
                Fiqurvarmi=1;
                x=4;
                y=0;
                if(FiqurYarat(fiqurindex,x,y,kvadratlar)==0)
                {
                    if(fiqurindex==19)
                    {
                        for(int i=0;i<10;i++) kvadratRengle(def,&kvadratlar[0][i]);
                        for(int i=0;i<20;i++) kvadratRengle(def,&kvadratlar[i][x]);
                    }
                    else
                    {
                        printf("You Lose!");
                        for(int i=0;i<20;i++) free(kvadratlar[i]);
                        free(kvadratlar);
                        for(int i=0;i<5;i++) free(SagCercive[i]);
                        free(SagCercive);
                        return 0;
                    }
                }
                bolme=2;
            }
            else
            {
                FiqurSil(fiqurindex,x,y,kvadratlar);
                if(FiqurYarat(fiqurindex,x,y+1,kvadratlar)==0) 
                {
                    if(fiqurindex==19)
                    {
                        if(y+1<20) for(int i=0;i<10;i++) kvadratRengle(def,&kvadratlar[y+1][i]);
                        else  for(int i=0;i<10;i++) kvadratRengle(def,&kvadratlar[y][i]);
                        for(int i=0;i<20;i++) kvadratRengle(def,&kvadratlar[i][x]);
                        for(int i=y+1;i>0;i--)
                        {
                            for(int j=0;j<10;j++)
                            {
                                kvadratlar[i][j].reng[0]=kvadratlar[i-1][j].reng[0];
                                kvadratlar[i][j].reng[1]=kvadratlar[i-1][j].reng[1];
                                kvadratlar[i][j].reng[2]=kvadratlar[i-1][j].reng[2];
                                kvadratlar[i][j].reng[3]=kvadratlar[i-1][j].reng[3];
                                kvadratlar[i][j].iscolored=kvadratlar[i-1][j].iscolored;
                            }
                        }
                    }
                    else FiqurYarat(fiqurindex,x,y,kvadratlar);
                    Fiqurvarmi=0;
                    yoxla(kvadratlar);
                }
                else y++;
            }
            start=clock();
        }
        
        if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS && Fiqurvarmi!=0)
        {
            FiqurSil(fiqurindex,x,y,kvadratlar);
            if(FiqurYarat(fiqurindex,x-1,y,kvadratlar)==0) FiqurYarat(fiqurindex,x,y,kvadratlar);
            else x--;
        }
        if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS && Fiqurvarmi!=0)
        {
            FiqurSil(fiqurindex,x,y,kvadratlar);
            if(FiqurYarat(fiqurindex,x+1,y,kvadratlar)==0) FiqurYarat(fiqurindex,x,y,kvadratlar);
            else x++;
        }
        if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS && Fiqurvarmi!=0) bolme=100;
        if(glfwGetKey(window,GLFW_KEY_SPACE)==GLFW_PRESS && Fiqurvarmi!=0)
        {
            int teze=Rotate(fiqurindex);
            FiqurSil(fiqurindex,x,y,kvadratlar);
            if(FiqurYarat(teze,x,y,kvadratlar)==0) FiqurYarat(fiqurindex,x,y,kvadratlar);
            else fiqurindex=teze;
        }
        for(clock_t i=clock();clock()<i+CLOCKS_PER_SEC/5;)
        glfwPollEvents();
        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}
