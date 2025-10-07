#ifndef _openGL_custom_func_H_
#define _openGL_custom_func_H_

#define pi (2*acos(-0.0))
#define EPS 1e-8

double roundTill(double x, double till);

struct point{ 
    double x,y,z;
    point();
    point(double a, double b, double c);
    point operator- ();
    point operator+ (double k);
    point operator+ (point p);
    point operator- (point p);
    point operator* (double k);
    point operator/ (double k);
    bool operator== (point p);
};

double modulousPoint(point a);
point unitPoint(point a);

double dot(point a, point b);
point cross(point a, point b);
point crossUnit(point a, point b);

double angleBetween(point a, point b);
point toPoint(point strt, point dir, double len);

point rotateVec(double angle, point a, point a_t);
point rotateVec3d(double angle, point vec, point wrt);


void drawAxesFunc(bool drawAxes);
void drawGridFunc(bool drawGrid);
void draw3dGridFunc(bool draw3dGrid);

void drawPoint(point p, point col);
void drawLine(point dir, point mid, point col, double len);
void drawSquare(double hlfLen, point midPoint, point axisW, point axisL, point col);
void drawRectangle(double hlfWLen, double hlfLen, point midPoint, point axisW, point axisL, point col);
void drawCube(double hfLen, point midPoint, point midAxis, point leftAxis, point col[]);
void drawCircle(double rad, point c, point axisW, point axisL, point col, int slices);
void drawPartCircle(double angXYL, double angXYH, double rad, point c, point axisW, point axisL, point col, int slices);
void drawSphere(double rad, point c, point col, int slices, int stacks);
void drawPartSphere(double angXYL, double angXYH, double angXZL, double angXZH, double rad, point c, point col, int slices, int stacks);
void drawCylinder(double h, double r, point strt, point axis, point col, int slices, int stacks);
void drawPartCylinder(double angXYL, double angXYH, double h, double r, point strt, point axis, point col, int slices, int stacks);
void drawCylinderFromMid(double h, double r, point center, point axis, point col, int slices, int stacks);
void drawPartCylinderFromMid(double angXYL, double angXYH, double h, double r, point center, point axis, point col, int slices, int stacks);
void drawEllipse(double a, double b, point c, point axisA, point axisB, point col, int slices);
void drawPartEllipse(double angXYL, double angXYH, double a, double b, point c, point axisA, point axisB, point col, int slices);


#endif