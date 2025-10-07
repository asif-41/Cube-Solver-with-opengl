#ifndef _RUBIK_CUBE_FRONT_END_H_
#define _RUBIK_CUBE_FRONT_END_H_

#include "FaceUnit.h"
#include "RubikCubeBackEnd.h"
#include <vector>
using namespace std;

class RubikCubeFrontEnd{
    
    //  front, right, back, left, top, ground order
    FaceUnit **faceUnits;
    vector<pair<int,int> > **adjacentFaces;
    static char *faceMapForward;
    static char *faceMapBackward;

    pair<int, int> isMoving;        //  face-id, distance
    int isSimulating;
    int simulationLoc;              
    vector<pair<char, int> > simMoves;
    double simulationSpeed;

    int numFaces;
    int dimen;

    bool printAxis;
    bool printEachAxis;
    double len;
    double offset;

    point midPoint;
    point midAxis;
    point midLeftAxis;
    point midFrontAxis;

    point axisColor;
    point *colorMap;

    void drawExtraFaces();
    void fillAdjacent();
    void reassignAxes();

    void faceRotate(int face, int dist, double angle);
    void faceAdjacentRotate(int face, int dist, double angle);
    void redefineFaceUnits(int face, int dir);

    void drawAxis();
    void drawEachAxis();
    
    int anglePlusMinus();
    void move(int face, int dist, double angle);
    void simulateAStep();

public:
    RubikCubeFrontEnd();
    RubikCubeFrontEnd(int dimen, double len, double offset, bool printAxis, bool printEachAxis, point axisColor,
              point midPoint, point midAxis, point midLeftAxis, 
              int **desc, point *colorMap);
    ~RubikCubeFrontEnd();

    void drawRubikCube();
    void print();

    void moveF(int dist, double angle);
    void moveB(int dist, double angle);
    void moveR(int dist, double angle);
    void moveL(int dist, double angle);
    void moveT(int dist, double angle);
    void moveG(int dist, double angle);

    RubikCubeBackEnd makeDummy();
    void simulateMoves(vector<pair<char,int> > moves, double angVel);
    void solve(double angVel);
    


    FaceUnit** getFaceColor();

    pair<int, int> getIsMoving();
    int getIsSimulating();
    int getSimulationLoc();
    vector<pair<char, int> > getSimMoves();
    double getSimulationSpeed();

    int getNumFaces();
    int getDimen();
    bool getPrintAxis();
    bool getPrintEachAxis();
    double getLen();
    double getOffset();
    point getMidPoint();
    point getMidAxis();
    point getMidLeftAxis();
    point getMidFrontAxis();
    point getAxisColor();
    point* getColorMap();
    vector<pair<int,int> > **getAdjacent();



    void setFaceUnits(FaceUnit **bleh);

    void setIsMoving(pair<int, int> bleh);
    void setIsSimulating(int bleh);
    void setSimulationLoc(int bleh);
    void setSimMoves(vector<pair<char, int> > bleh);
    void setSimulationSpeed(double bleh);

    void setDimen(int bleh);
    void setPrintAxis(bool bleh);
    void setPrintEachAxis(bool bleh);
    void setLen(double bleh);
    void setOffset(double bleh);
    void setMidPoint(point bleh);
    void setMidAxis(point bleh);
    void setMidLeftAxis(point bleh);
    void setAxisColor(point bleh);
    void setColorMap(point *bleh);
    void setAxes(point midAxis, point midLeftAxis);
};

#endif