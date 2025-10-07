#ifndef _openGL_custom_func_CPP_
#define _openGL_custom_func_CPP_

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>
#include <GL/glut.h>

#include "openGL_custom_func.h"

double roundTill(double x, double till){
    double m = 1.0;
    for(int i=0; i<till; i++) m *= 10.0;

    double ret = double(int(x * m + 0.5))/m;
    return ret;
}

point::point() {}
point::point(double a, double b, double c){
    x = a;
    y = b; 
    z = c;
}
point point::operator- () {
    return point(-x,-y,-z);
}
point point::operator+ (double k) {
    return point(x+k, y+k, z+k);
}
point point::operator+ (point p) {
    return point(x+p.x, y+p.y, z+p.z);
}
point point::operator- (point p) {
    return point(x-p.x, y-p.y, z-p.z);
}
point point::operator* (double k) {
    return point(x*k, y*k, z*k);
}
point point::operator/ (double k) {
    return point(x/k, y/k, z/k);
}
bool point::operator== (point p) {
    return fabs(p.x-x)<EPS && fabs(p.y-y)<EPS && fabs(p.z-z)<EPS;
}


double modulousPoint(point a){
    return sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
}
point unitPoint(point a){
    double l = sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
    if(fabs(l) < EPS) l = 1.0;
    return point(a.x/l, a.y/l, a.z/l);
}
double dot(point a, point b){
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
point cross(point a, point b){
    return 
        point(
            a.y*b.z-a.z*b.y,
            -(a.x*b.z-a.z*b.x),
            a.x*b.y-a.y*b.x
    );
}
point crossUnit(point a, point b){
    return unitPoint(
        point( 
            cross(a, b)
    ));
}
double angleBetween(point a, point b){
    double d = dot(a, b);
    double l = modulousPoint(a) * modulousPoint(b);
    double dd = d/l;

    dd = roundTill(dd, 5);
    return acos(dd)*180.0/pi;
}
point toPoint(point strt, point dir, double len){
    point unitDir = unitPoint(dir);
    return point(
        strt.x+len*unitDir.x, strt.y+len*unitDir.y, strt.z+len*unitDir.z
    );
}
point rotateVec(double angle, point a, point a_t){
    a = unitPoint(a);
    a_t = unitPoint(a_t);
    angle = angle*pi/180.0;
    return unitPoint(point(
        a.x*cos(angle)+a_t.x*sin(angle),
        a.y*cos(angle)+a_t.y*sin(angle),
        a.z*cos(angle)+a_t.z*sin(angle)
    ));
}
point rotateVec3d(double angle, point vec, point wrt){
    point temp = crossUnit(wrt, vec);
    point temp1 = crossUnit(temp, wrt);
    point rotProj = rotateVec(angle, temp1, temp);
    double angBet = 90 - angleBetween(vec, wrt);
    point ret = rotateVec(angBet, unitPoint(rotProj), unitPoint(wrt));  
    
    return ret;
}



void drawAxesFunc(bool drawAxes){
    if(drawAxes){
        glPushMatrix();

        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{

            // X-Axis
            glVertex3d(-100, 0, 0);
            glVertex3d(100, 0, 0);

            // X-Axis label
            glVertex3d(80, 10, 10);
            glVertex3d(80, 0, 0);
            glVertex3d(80, 0, 10);
            glVertex3d(80, 10, 0);
            
            // Y-Axis
            glVertex3d(0, -100, 0);
            glVertex3d(0, 100, 0);

            // Y-Axis label
            glVertex3d(5, 80, 5);
            glVertex3d(0, 80, 10);
            glVertex3d(10, 80, 10);
            glVertex3d(0, 80, 0);
            
            // Z-Axis
            glVertex3d(0, 0, -100);
            glVertex3d(0, 0, 100);
        }glEnd();

        glPopMatrix();
    }
}

void drawGridFunc(bool drawGrid){
    if(drawGrid){
        glPushMatrix();
        
        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{
            for(int i=-19; i<20; i++){
                // X-Axis
                glVertex3d(-100, i*5, 0);
                glVertex3d(100, i*5, 0);
                
                // Y-Axis
                glVertex3d(i*5, -100, 0);
                glVertex3d(i*5, 100, 0);
            }
        }glEnd();
        glPopMatrix();
    }
}

void draw3dGridFunc(bool draw3dGrid){
    if(draw3dGrid){
        glPushMatrix();
        
        glTranslated(0, 0, 0);
        glColor3d(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{
            for(int i=-9; i<10; i++){
                {
                    // X-Y Plane
                    // X-Axis
                    glVertex3d(-100, i*10, 0);
                    glVertex3d(100, i*10, 0);                
                    // Y-Axis
                    glVertex3d(i*10, -100, 0);
                    glVertex3d(i*10, 100, 0);
                }
                {
                    // X-Z Plane
                    // X-Axis
                    glVertex3d(-100, 0, i*10);
                    glVertex3d(100, 0, i*10);                
                    // Z-Axis
                    glVertex3d(i*10, 0, -100);
                    glVertex3d(i*10, 0, 100);
                }
                {
                    // Z-Y Plane
                    // Z-Axis
                    glVertex3d(0, i*10, -100);
                    glVertex3d(0, i*10, 100);                
                    // Y-Axis
                    glVertex3d(0, -100, i*10);
                    glVertex3d(0, 100, i*10);
                }
            }
        }glEnd();
        glPopMatrix();
    }

}



void drawPoint(point p, point col){
    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    glBegin(GL_POINTS);
    glVertex3d(p.x,p.y,p.z);
    glEnd();
    glPopMatrix();
}

void drawLine(point dir, point mid, point col, double len){
    glPushMatrix();
    glColor3d(col.x,col.y,col.z);
    point unitA = unitPoint(dir);
    double l = len/2;
    glBegin(GL_LINES);
        glVertex3d(l*unitA.x+mid.x, l*unitA.y+mid.y, l*unitA.z+mid.z);
        glVertex3d(-l*unitA.x+mid.x, -l*unitA.y+mid.y, -l*unitA.z+mid.z);
    glEnd();
    glPopMatrix();
}

void drawSquare(double hlfLen, point midPoint, point axisW, point axisL, point col){
    double a = hlfLen*2;
    axisW = unitPoint(axisW);
    axisL = unitPoint(axisL);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(midPoint.x, midPoint.y, midPoint.z);

    glBegin(GL_QUADS);{
        glVertex3d(axisW.x*a/2+axisL.x*a/2, axisW.y*a/2+axisL.y*a/2, axisW.z*a/2+axisL.z*a/2);
        glVertex3d(axisW.x*a/2-axisL.x*a/2, axisW.y*a/2-axisL.y*a/2, axisW.z*a/2-axisL.z*a/2);
        glVertex3d(-axisW.x*a/2-axisL.x*a/2, -axisW.y*a/2-axisL.y*a/2, -axisW.z*a/2-axisL.z*a/2);
        glVertex3d(-axisW.x*a/2+axisL.x*a/2, -axisW.y*a/2+axisL.y*a/2, -axisW.z*a/2+axisL.z*a/2);
    }glEnd();
    glPopMatrix();
}

void drawRectangle(double hlfWLen, double hlfLen, point midPoint, point axisW, point axisL, point col){
    double a = hlfWLen*2;
    double b = hlfLen*2;
    axisW = unitPoint(axisW);
    axisL = unitPoint(axisL);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(midPoint.x, midPoint.y, midPoint.z);

    glBegin(GL_QUADS);{
        glVertex3d(axisW.x*a/2+axisL.x*b/2, axisW.y*a/2+axisL.y*b/2, axisW.z*a/2+axisL.z*b/2);
        glVertex3d(axisW.x*a/2-axisL.x*b/2, axisW.y*a/2-axisL.y*b/2, axisW.z*a/2-axisL.z*b/2);
        glVertex3d(-axisW.x*a/2-axisL.x*b/2, -axisW.y*a/2-axisL.y*b/2, -axisW.z*a/2-axisL.z*b/2);
        glVertex3d(-axisW.x*a/2+axisL.x*b/2, -axisW.y*a/2+axisL.y*b/2, -axisW.z*a/2+axisL.z*b/2);
    }glEnd();
    glPopMatrix();
}

void drawCircle(double rad, point c, point axisW, point axisL, point col, int slices){

    point temp = crossUnit(axisW, axisL);
    double ang = angleBetween(temp, point(0,0,1));
    temp = crossUnit(temp, point(0,0,1));

    point points[slices+1];
    
        for(int j=0; j<=slices; j++){
            double curA = j*(360.0/slices)*(pi/180.0);
            points[j] = point(rad*cos(curA), rad*sin(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawPartCircle(double angXYL, double angXYH, double rad, point c, point axisW, point axisL, point col, int slices){

    point points[slices+1];
    point temp = crossUnit(axisW, axisL);
    double ang = angleBetween(temp, point(0,0,1));
    temp = crossUnit(temp, point(0,0,1));

        for(int j=0; j<=slices; j++){
            double curA = (angXYL+j*((angXYH-angXYL)/slices))*(pi/180.0);
            points[j] = point(rad*cos(curA), rad*sin(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawCube(double hfLen, point midPoint, point midAxis, point leftAxis, point col[]){
    
    double a = hfLen*2;
    midAxis = unitPoint(midAxis);
    leftAxis = unitPoint(leftAxis);
    point frontAxis = crossUnit(midAxis, leftAxis);

    double len = sqrt(3*a*a);
    point A = unitPoint( midAxis+frontAxis+leftAxis);
    point B = unitPoint( midAxis+frontAxis-leftAxis);
    point C = unitPoint( -midAxis+frontAxis-leftAxis);
    point D = unitPoint( -midAxis+frontAxis+leftAxis);

    glPushMatrix();
    glTranslated(midPoint.x, midPoint.y, midPoint.z);

    glBegin(GL_QUADS);{
        // front
        glColor3d(col[0].x, col[0].y, col[0].z);
        glVertex3d(A.x*len/2, A.y*len/2, A.z*len/2);
        glVertex3d(B.x*len/2, B.y*len/2, B.z*len/2);
        glVertex3d(C.x*len/2, C.y*len/2, C.z*len/2);
        glVertex3d(D.x*len/2, D.y*len/2, D.z*len/2);
        
        // right
        glColor3d(col[1].x, col[1].y, col[1].z);
        glVertex3d(-A.x*len/2, -A.y*len/2, -A.z*len/2);
        glVertex3d(-D.x*len/2, -D.y*len/2, -D.z*len/2);
        glVertex3d(+B.x*len/2, +B.y*len/2, +B.z*len/2);
        glVertex3d(+C.x*len/2, +C.y*len/2, +C.z*len/2);
        
        // back
        glColor3d(col[2].x, col[2].y, col[2].z);
        glVertex3d(-A.x*len/2, -A.y*len/2, -A.z*len/2);
        glVertex3d(-B.x*len/2, -B.y*len/2, -B.z*len/2);
        glVertex3d(-C.x*len/2, -C.y*len/2, -C.z*len/2);
        glVertex3d(-D.x*len/2, -D.y*len/2, -D.z*len/2);
        
        // left
        glColor3d(col[3].x, col[3].y, col[3].z);
        glVertex3d(A.x*len/2, A.y*len/2, A.z*len/2);
        glVertex3d(D.x*len/2, D.y*len/2, D.z*len/2);
        glVertex3d(-B.x*len/2, -B.y*len/2, -B.z*len/2);
        glVertex3d(-C.x*len/2, -C.y*len/2, -C.z*len/2);
        
        // top
        glColor3d(col[4].x, col[4].y, col[4].z);
        glVertex3d(A.x*len/2, A.y*len/2, A.z*len/2);
        glVertex3d(B.x*len/2, B.y*len/2, B.z*len/2);
        glVertex3d(-D.x*len/2, -D.y*len/2, -D.z*len/2);
        glVertex3d(-C.x*len/2, -C.y*len/2, -C.z*len/2);
        
        // bottom
        glColor3d(col[5].x, col[5].y, col[5].z);
        glVertex3d(-A.x*len/2, -A.y*len/2, -A.z*len/2);
        glVertex3d(-B.x*len/2, -B.y*len/2, -B.z*len/2);
        glVertex3d(+D.x*len/2, +D.y*len/2, +D.z*len/2);
        glVertex3d(+C.x*len/2, +C.y*len/2, +C.z*len/2);
    }glEnd();
    glPopMatrix();
}

void drawSphere(double rad, point c, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    for(int i=0; i<=stacks; i++){
        double curH = i*(rad/stacks);
        double curR = sqrt(rad*rad - curH*curH);

        for(int j=0; j<=slices; j++){
            double curA = j*(360.0/slices)*(pi/180.0);
            points[i][j] = point(curR*cos(curA), curR*sin(curA), curH);
        }
    }
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    
    glBegin(GL_QUADS);
    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);

            glVertex3d(points[i][j].x,points[i][j].y,-points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,-points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,-points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,-points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawPartSphere(double angXYL, double angXYH, double angXZL, double angXZH, double rad, point c, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double lowH = rad*sin(angXZL*pi/180.0);
    double highH = rad*sin(angXZH*pi/180.0);

    for(int i=0; i<=stacks; i++){
        double curH = lowH + i*( highH-lowH )/stacks;
        double curR = sqrt(rad*rad - curH*curH);

        for(int j=0; j<=slices; j++){
            double curA = (angXYL+j*((angXYH-angXYL)/slices))*(pi/180.0);
            points[i][j] = point(curR*cos(curA), curR*sin(curA), curH);
        }
    }
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    
    glBegin(GL_QUADS);
    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawCylinder(double h, double r, point strt, point axis, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double hStep = h/stacks;
    double angStep = 360.0/slices;

    for(int i=0; i<=stacks; i++){
        double curH = i*hStep;
        for(int j=0; j<=slices; j++){
            double curAng = j*angStep*pi/180.0;
            points[i][j] = point(
                r*cos(curAng), r*sin(curAng), curH
            );
        }
    }
    point rotAxis = crossUnit(point(0,0,1), axis);
    double angg = angleBetween(point(0,0,1), axis);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(strt.x, strt.y, strt.z);
    glRotated(angg, rotAxis.x, rotAxis.y, rotAxis.z);
    glBegin(GL_QUADS);

    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawPartCylinder(double angXYL, double angXYH, double h, double r, point strt, point axis, point col, int slices, int stacks){
    point points[stacks+1][slices+1];
    double hStep = h/stacks;
    double angStep = (angXYH-angXYL) / slices;

    for(int i=0; i<=stacks; i++){
        double curH = i*hStep;
        for(int j=0; j<=slices; j++){
            double curAng = (angXYL + j*angStep)*pi/180.0;
            points[i][j] = point(
                r*cos(curAng), r*sin(curAng), curH
            );
        }
    }
    point rotAxis = crossUnit(point(0,0,1), axis);
    double angg = angleBetween(point(0,0,1), axis);

    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(strt.x, strt.y, strt.z);
    glRotated(angg, rotAxis.x, rotAxis.y, rotAxis.z);
    glBegin(GL_QUADS);

    for(int i=0; i<stacks; i++){
        for(int j=0; j<slices; j++){
            glVertex3d(points[i][j].x,points[i][j].y,points[i][j].z);
            glVertex3d(points[i][j+1].x,points[i][j+1].y,points[i][j+1].z);
            glVertex3d(points[i+1][j+1].x,points[i+1][j+1].y,points[i+1][j+1].z);
            glVertex3d(points[i+1][j].x,points[i+1][j].y,points[i+1][j].z);
        }
    }
    glEnd();
    glPopMatrix();
}

void drawCylinderFromMid(double h, double r, point center, point axis, point col, int slices, int stacks){
    point strt = toPoint(center, -axis, h/2.0);
    drawCylinder(h, r, strt, axis, col, slices, stacks);
}

void drawPartCylinderFromMid(double angXYL, double angXYH, double h, double r, point center, point axis, point col, int slices, int stacks){
    point strt = toPoint(center, -axis, h/2.0);
    drawPartCylinder(angXYL, angXYH, h, r, strt, axis, col, slices, stacks);
}

void drawEllipse(double a, double b, point c, point axisA, point axisB, point col, int slices){

    point temp = crossUnit(axisA, axisB);
    double ang = angleBetween(temp, point(0,0,1));
    temp = crossUnit(temp, point(0,0,1));

    point points[slices+1];
    
        for(int j=0; j<=slices; j++){
            double curA = j*(360.0/slices)*(pi/180.0);
            points[j] = point(a*sin(curA), b*cos(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}

void drawPartEllipse(double angXYL, double angXYH, double a, double b, point c, point axisA, point axisB, point col, int slices){

    point points[slices+1];
    point temp = crossUnit(axisA, axisB);
    double ang = angleBetween(temp, point(0,0,1));
    temp = crossUnit(temp, point(0,0,1));

        for(int j=0; j<=slices; j++){
            double curA = (angXYL+j*((angXYH-angXYL)/slices))*(pi/180.0);
            points[j] = point(a*sin(curA), b*cos(curA), 0);
        }
    
    glPushMatrix();
    glColor3d(col.x, col.y, col.z);
    glTranslated(c.x, c.y, c.z);
    glRotated(ang, temp.x, temp.y, temp.z);
    
    glBegin(GL_LINES);
        for(int j=0; j<slices; j++){
            glVertex3d(points[j].x,points[j].y,points[j].z);
            glVertex3d(points[j+1].x,points[j+1].y,points[j+1].z);
        }
    glEnd();
    glPopMatrix();
}



#endif