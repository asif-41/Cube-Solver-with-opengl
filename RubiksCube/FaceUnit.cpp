#ifndef _FACE_UNIT_H_
#define _FACE_UNIT_H_

#include <stdio.h>

#include "openGL_custom_func.h"
#include "openGL_custom_func.cpp"

#include "FaceUnit.h"
using namespace std;


FaceUnit::FaceUnit(){
    len = 0;
    printAxis = false;
    colorMap = -1;
    color = point(0,0,0);
    axisColor = point(0,0,0);
    midPoint = point(0,0,0);
    midUpAxis = point(0,0,0);
    midLeftAxis = point(0,0,0);
    midFrontAxis = point(0,0,0);
}

FaceUnit::FaceUnit(double len, point midPoint, point midUpAxis, point midLeftAxis, point axisColor, int colorMap, point color, bool printAxis){
    this->len = len;
    this->midPoint = midPoint;
    this->midUpAxis = unitPoint(midUpAxis);
    this->midLeftAxis = unitPoint(midLeftAxis);
    this->midFrontAxis = crossUnit(midUpAxis, midLeftAxis);
    this->axisColor = axisColor;
    this->printAxis = printAxis;
    this->colorMap = colorMap;
    this->color = color;
    this->printAxis = printAxis;
}

FaceUnit::~FaceUnit(){ }

void FaceUnit::drawAxis(){
    if(! printAxis) return ;

    double len_prime = 3*sqrt(2)*len;
    drawLine(midUpAxis, midPoint, axisColor, len_prime);
    drawLine(midLeftAxis, midPoint, axisColor, len_prime);
    drawLine(midFrontAxis, midPoint, axisColor, len_prime);
}

void FaceUnit::drawFaceUnit(){
    this->drawAxis();
    ::drawSquare(len/2, midPoint, midUpAxis, midLeftAxis, color);
}

double FaceUnit::getLen() { return len; }
bool FaceUnit::getPrintAxis() { return printAxis; }
int FaceUnit::getColorMap() { return colorMap; }
point FaceUnit::getColor() { return color; }
point FaceUnit::getAxisColor() { return axisColor; }
point FaceUnit::getMidPoint() { return midPoint; }
point FaceUnit::getMidUpAxis() { return midUpAxis; }
point FaceUnit::getMidLeftAxis() { return midLeftAxis; }
point FaceUnit::getMidFrontAxis() { return midFrontAxis; }

void FaceUnit::setLen(double bleh) { len = bleh; }
void FaceUnit::setPrintAxis(bool bleh) { printAxis = bleh; }
void FaceUnit::setColorMap(int bleh) { colorMap = bleh; }
void FaceUnit::setColor(point bleh) { color = bleh; }
void FaceUnit::setAxisColor(point bleh) { axisColor = bleh; }
void FaceUnit::setMidPoint(point bleh) { midPoint = bleh; }
void FaceUnit::setMidUpAxis(point bleh) { 
    midUpAxis = unitPoint(bleh); 
    midFrontAxis = crossUnit(midUpAxis, midLeftAxis);
}
void FaceUnit::setMidLeftAxis(point bleh) { 
    midLeftAxis = unitPoint(bleh); 
    midFrontAxis = crossUnit(midUpAxis, midLeftAxis);
}
void FaceUnit::setAxes(point midUpAxis, point midLeftAxis) { 
    this->midUpAxis = unitPoint(midUpAxis); 
    this->midLeftAxis = unitPoint(midLeftAxis);
    this->midFrontAxis = crossUnit(midUpAxis, midLeftAxis);
}

void FaceUnit::print(){
    printf("FaceUnit: %lf %lf %lf\n", color.x, color.y, color.z);
}



#endif