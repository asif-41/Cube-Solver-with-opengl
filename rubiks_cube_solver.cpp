#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

#include "RubiksCube/openGL_custom_func.h"
#include "RubiksCube/openGL_custom_func.cpp"

#include "RubiksCube/FaceUnit.h"
#include "RubiksCube/FaceUnit.cpp"
#include "RubiksCube/RubikCubeFrontEnd.h"
#include "RubiksCube/RubikCubeFrontEnd.cpp"
#include "RubiksCube/RubikCubeBackEnd.h"
#include "RubiksCube/RubikCubeBackEnd.cpp"



#define pi (2*acos(-0.0))
#define EPS 1e-8

//  TASK 2
bool drawGrid = true;
bool drawAxes = true;
bool draw3dGrid = false;

double step = 1.0;
double angleStep = 2.5;

//  TASK 1
point cameraLoc = point(40, 35, 30);
// point cameraLoc = point(100, 100, 100);
point cameraUp = unitPoint(point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)+3));
point cameraLook = unitPoint(point(-1.0/sqrt(3), -1.0/sqrt(3), -1.0/sqrt(3)));
// point cameraRight = point(-1.0/sqrt(2), 1.0/sqrt(2), 0);
// point cameraLoc = point(0, 0, 250);
// point cameraUp = point(0, 1, 0);
// point cameraLook = point(0, 0, -1);
// point cameraRight = point(1, 0, 0);



//  FaceUnit
// double len = 10;
// point midPoint = point(0.0, 1.0, 1.0);
// point midAxis = point(0,0,1);
// point leftAxis = point(0,-1,0);

// point axisColor = point(0.925, 0.396, 0.854); // purple
// point cubeCol = point(0.729, 0.709, 0.709);
// FaceUnit *ff = new FaceUnit(len, midPoint, midAxis, leftAxis, axisColor, cubeCol, true);


//  rubiks_cube
// front, right, back, left, top, bottom order

double simVel = 2.5/5.0;
double d = 3;
double dimen = 3;
double len = 10;
double offset = 0.5;
double printAxis = true;
double printEachAxis = false;
point midPoint = point(0.0, 0.0, 0.0);
point midAxis = point(0,0,1);
point leftAxis = point(1,-1,0);

point axisColor = point(0.925, 0.396, 0.854); // purple
point colorMap[] = {
        point(0.729, 0.709, 0.709), // grey 0
        point(0.819, 0.137, 0.137), // red 1
        point(0.925, 0.905, 0.317), // yellow 2
        point(0.956, 0.423, 0.023), // orange 3
        point(0.396, 0.870, 0.925), // cyan 4
        point(0.423, 0.925, 0.396), // green 5
        point(0.607, 0.403, 0.254)  // white 6
};
int **initDesc() {
    int temp[6][9] = {
        {1, 0, 1, 5, 0, 0, 5, 5, 3},
        {2, 2, 5, 1, 1, 1, 2, 1, 0},
        {1, 3, 2, 5, 2, 0, 3, 1, 0},
        {1, 2, 0, 4, 3, 3, 5, 0, 3},
        {5, 4, 0, 4, 4, 3, 4, 5, 4},
        {2, 2, 4, 3, 5, 4, 3, 2, 4}
    };
    int **desc = new int*[6];
    for(int i=0; i<6; i++){
        desc[i] = new int[9];
        for(int j=0; j<9; j++) desc[i][j] = temp[i][j];
    }
    return desc;
}

RubikCubeFrontEnd *rubikCube = new RubikCubeFrontEnd(dimen, len, offset, printAxis, printEachAxis, axisColor,
              midPoint, midAxis, leftAxis, initDesc(), colorMap);
              



void keyboardListener(unsigned char key, int x, int y);
void specialKeyListener(int key, int x, int y);
void mouseListener(int button, int state, int x, int y);

void display();
void animate();
void init();




int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    
    glutCreateWindow("Hello");

    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialKeyListener);
    glutMouseFunc(mouseListener);
    glutDisplayFunc(display);
    glutIdleFunc(animate);
    init();

    glutMainLoop();
    return 0;
}


void keyboardListener(unsigned char key, int x, int y){
    point cameraRight = crossUnit(cameraLook, cameraUp);
    point prevCameraLook = cameraLook;
    point prevCameraUp = prevCameraUp;

    point temp, temp1, temp2;

    switch(key){
        case 'x':
            drawAxes==true ? drawAxes=false : drawAxes=true;
            break;
        case 'g':
            drawGrid==true ? drawGrid=false : drawGrid=true;
            break;
        case 'G':
            draw3dGrid==true ? draw3dGrid=false : draw3dGrid=true;
            break;


        case 'l':
            cameraLook = -cameraLook;
            break;
        case '1':
            cameraLook = rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '2':
            cameraLook = rotateVec(-angleStep, cameraLook, -cameraRight);
            break;
        case '3':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, -prevCameraLook);
            break;
        case '4':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, -prevCameraLook);
            break;
        case '5':
            cameraUp = rotateVec(-angleStep, cameraUp, -cameraRight);
            break;
        case '6':
            cameraUp = rotateVec(+angleStep, cameraUp, -cameraRight);
            break;
        case '7':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '8':
            cameraLook = rotateVec(angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(-angleStep, cameraLook, -cameraRight);
            break;
        case '9':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(angleStep, cameraLook, -cameraRight);
            break;
        case '0':
            cameraLook = rotateVec(-angleStep, cameraLook, cameraUp);
            cameraUp = rotateVec(-angleStep, cameraUp, -prevCameraLook);
            cameraLook = rotateVec(-angleStep, cameraLook, -cameraRight);
            break;
        case '-':
            temp = rotateVec(-angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(-angleStep*pi/180)+cameraLoc.y*sin(-angleStep*pi/180),
                              -cameraLoc.x*sin(-angleStep*pi/180)+cameraLoc.y*cos(-angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(-angleStep*pi/180)+cameraLook.y*sin(-angleStep*pi/180),
                              -cameraLook.x*sin(-angleStep*pi/180)+cameraLook.y*cos(-angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(-angleStep*pi/180)+cameraUp.y*sin(-angleStep*pi/180),
                              -cameraUp.x*sin(-angleStep*pi/180)+cameraUp.y*cos(-angleStep*pi/180), cameraUp.z);
            break;
        case '+':
            temp = rotateVec(angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(angleStep*pi/180)+cameraLoc.y*sin(angleStep*pi/180),
                              -cameraLoc.x*sin(angleStep*pi/180)+cameraLoc.y*cos(angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(angleStep*pi/180)+cameraLook.y*sin(angleStep*pi/180),
                              -cameraLook.x*sin(angleStep*pi/180)+cameraLook.y*cos(angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(angleStep*pi/180)+cameraUp.y*sin(angleStep*pi/180),
                              -cameraUp.x*sin(angleStep*pi/180)+cameraUp.y*cos(angleStep*pi/180), cameraUp.z);
            break;





        case 'w':
            break;
        case 's':
            break;
        case 'd':
            temp = rotateVec(-angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(-angleStep*pi/180)+cameraLoc.y*sin(-angleStep*pi/180),
                              -cameraLoc.x*sin(-angleStep*pi/180)+cameraLoc.y*cos(-angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(-angleStep*pi/180)+cameraLook.y*sin(-angleStep*pi/180),
                              -cameraLook.x*sin(-angleStep*pi/180)+cameraLook.y*cos(-angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(-angleStep*pi/180)+cameraUp.y*sin(-angleStep*pi/180),
                              -cameraUp.x*sin(-angleStep*pi/180)+cameraUp.y*cos(-angleStep*pi/180), cameraUp.z);
            break;
        case 'a':
            temp = rotateVec(angleStep, point(1,0,0), point(0,1,0)); 

            cameraLoc = point(cameraLoc.x*cos(angleStep*pi/180)+cameraLoc.y*sin(angleStep*pi/180),
                              -cameraLoc.x*sin(angleStep*pi/180)+cameraLoc.y*cos(angleStep*pi/180), cameraLoc.z);
            cameraLook = point(cameraLook.x*cos(angleStep*pi/180)+cameraLook.y*sin(angleStep*pi/180),
                              -cameraLook.x*sin(angleStep*pi/180)+cameraLook.y*cos(angleStep*pi/180), cameraLook.z);
            cameraUp = point(cameraUp.x*cos(angleStep*pi/180)+cameraUp.y*sin(angleStep*pi/180),
                              -cameraUp.x*sin(angleStep*pi/180)+cameraUp.y*cos(angleStep*pi/180), cameraUp.z);
            break;



        case 'f':
            rubikCube->moveF(-d*angleStep);
            break;
        case 'F':
            rubikCube->moveF(d*angleStep);
            break;

        case 'r':
            rubikCube->moveR(-d*angleStep);
            break;
        case 'R':
            rubikCube->moveR(+d*angleStep);
            break;

        case 'b':
            rubikCube->moveB(-d*angleStep);
            break;
        case 'B':
            rubikCube->moveB(+d*angleStep);
            break;

        case 'l':
            rubikCube->moveL(-d*angleStep);
            break;
        case 'L':
            rubikCube->moveL(+d*angleStep);
            break;

        case 't':
            rubikCube->moveT(-d*angleStep);
            break;
        case 'T':
            rubikCube->moveT(+d*angleStep);
            break;

        case 'm':
            rubikCube->moveG(-d*angleStep);
            break;
        case 'M':
            rubikCube->moveG(+d*angleStep);
            break;


        case 'S':
            rubikCube->solve(simVel);
            break;
        default:
            break;
    }
}

void specialKeyListener(int key, int x, int y){
    point cameraRight = crossUnit(cameraLook, cameraUp);

    switch(key){
		case GLUT_KEY_DOWN:
            cameraLoc.x -= cameraLook.x*step;
            cameraLoc.y -= cameraLook.y*step;
            cameraLoc.z -= cameraLook.z*step;		
			break;
		case GLUT_KEY_UP:
            cameraLoc.x += cameraLook.x*step;
            cameraLoc.y += cameraLook.y*step;
            cameraLoc.z += cameraLook.z*step;	
			break;

		case GLUT_KEY_RIGHT:
            cameraLoc.x += cameraRight.x*step;
            cameraLoc.y += cameraRight.y*step;
            cameraLoc.z += cameraRight.z*step;
			break;
		case GLUT_KEY_LEFT:
            cameraLoc.x -= cameraRight.x*step;
            cameraLoc.y -= cameraRight.y*step;
            cameraLoc.z -= cameraRight.z*step;
			break;
		case GLUT_KEY_PAGE_DOWN:
            cameraLoc.x -= cameraUp.x*step;
            cameraLoc.y -= cameraUp.y*step;
            cameraLoc.z -= cameraUp.z*step;
			break;
		case GLUT_KEY_PAGE_UP:
            cameraLoc.x += cameraUp.x*step;
            cameraLoc.y += cameraUp.y*step;
            cameraLoc.z += cameraUp.z*step;
			break;

		case GLUT_KEY_INSERT:
			break;

		default:
			break;
	}
}

void mouseListener(int button, int state, int x, int y){

}


void animate(){
    glutPostRedisplay();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(cameraLoc.x,cameraLoc.y,cameraLoc.z,   
             cameraLoc.x+cameraLook.x,cameraLoc.y+cameraLook.y,cameraLoc.z+cameraLook.z,   
             cameraUp.x,cameraUp.y,cameraUp.z);
    glMatrixMode(GL_MODELVIEW);

    drawAxesFunc(drawAxes);
    drawGridFunc(drawGrid);
    draw3dGridFunc(draw3dGrid);

    rubikCube->drawRubikCube();
    // cube->drawCube();
    // ff->drawFaceUnit();

    //  TASK 1
    // point cubeCol[6] = {
    //     point(1.0, 0.0, 1.0),
    //     point(1.0, 0.25, 0.0),
    //     point(1.0, 1.0, 0.0),
    //     point(1.0, 0.0, 0.0),
    //     point(0.0, 0.1, 1.0),
    //     point(0.0, 0.0, 1.0)
    // };

    // drawCube(25, point(0, 0, 0), midAxis, rightAxis, cubeCol);

    // drawLine(midAxis, point(0,0,0), point(1,0,0), 100);
    // drawLine(rightAxis, point(0,0,0), point(0,1,0), 100);
    // drawLine(crossUnit(midAxis, rightAxis), point(0,0,0), point(0,0,1), 100);

    // drawSquare(15, point(0,0,0), point(0,1,1), point(1,-1,1), point(1,0,0));

    // drawRectangle(30, 10, point(0,0,0), point(1, 1, 1), point(1.0, 0.5, 0));
    // glColor3d(1, 0, 0);
    // glBegin(GL_LINES);
    // glVertex3d(-50, -50, -50);
    // glVertex3d(50, 50, 50);
    // glEnd();

    glutSwapBuffers();
}

void init(){
    glClearColor(0, 0, 0, 0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(80, 1, 1, 1000.0);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}


