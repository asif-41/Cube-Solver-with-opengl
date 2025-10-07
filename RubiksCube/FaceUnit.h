#ifndef _FACE_UNIT_CPP_
#define _FACE_UNIT_CPP_

#define pi (2*acos(-0.0))
#define EPS 1e-8

class FaceUnit{
    double len;
    bool printAxis;

    int colorMap;
    point color;
    point axisColor;

    point midPoint;

    point midUpAxis;
    point midLeftAxis;
    point midFrontAxis;

    void drawAxis();
public:
    FaceUnit();
    FaceUnit(double len, point midPoint, point midUpAxis, point midLeftAxis, point axisColor, int colorMap, point color, bool printAxis);
    ~FaceUnit();

    void drawFaceUnit();
    void print();

    double getLen();
    bool getPrintAxis();
    int getColorMap();
    point getColor();
    point getAxisColor();
    point getMidPoint();
    point getMidUpAxis();
    point getMidLeftAxis();
    point getMidFrontAxis();
    
    void setLen(double bleh);
    void setPrintAxis(bool bleh);
    void setColorMap(int bleh);
    void setColor(point bleh);
    void setAxisColor(point bleh);
    void setMidPoint(point bleh);
    void setMidUpAxis(point bleh);
    void setMidLeftAxis(point bleh);
    void setAxes(point midUpAxis, point midLeftAxis);
};

#endif