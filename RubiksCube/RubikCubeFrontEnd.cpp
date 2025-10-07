#ifndef _RUBIK_CUBE_FRONT_END_CPP_
#define _RUBIK_CUBE_FRONT_END_CPP_

#include <stdio.h>
#include <vector>

#include "openGL_custom_func.h"
#include "openGL_custom_func.cpp"

#include "FaceUnit.h"
#include "RubikCubeBackEnd.h"

#include "RubikCubeFrontEnd.h"
using namespace std;


char *RubikCubeFrontEnd::faceMapForward = (char*) "FRBLTG";
char *RubikCubeFrontEnd::faceMapBackward = (char*) "frbltg";



// baki
void RubikCubeFrontEnd::faceRotate(int face, int dist, double angle){
    point MU, ML, MP, f_MP;

    //  FACE ROTATE

    MU = rotateVec(angle, faceUnits[face][0].getMidUpAxis(), -faceUnits[face][0].getMidLeftAxis());
    ML = crossUnit(faceUnits[face][0].getMidFrontAxis(), MU);

    f_MP = faceUnits[face][4].getMidPoint();

    int c = dimen*dimen;
    for(int i=0; i<c; i++){
        point vec = faceUnits[face][i].getMidPoint()-f_MP;
        point t_MP_vec = rotateVec(angle, vec, crossUnit(vec, faceUnits[face][i].getMidFrontAxis()));
        MP = toPoint(f_MP, t_MP_vec, modulousPoint(vec));

        faceUnits[face][i].setMidPoint(MP);
        faceUnits[face][i].setMidUpAxis(MU);
        faceUnits[face][i].setMidLeftAxis(ML);
    }
}

// baki
void RubikCubeFrontEnd::faceAdjacentRotate(int face, int dist, double angle){
    for(int i=0; i<(int)adjacentFaces[face].size(); i++){
        int f,c;
        f = adjacentFaces[face][i].first;
        c = adjacentFaces[face][i].second;

        point MF_new, MU_new, ML_new, MP_new;

        point norm = crossUnit(faceUnits[face][0].getMidFrontAxis(), faceUnits[f][c].getMidFrontAxis());
        MF_new = rotateVec(angle, faceUnits[f][c].getMidFrontAxis(), -norm);
        point norm_new = rotateVec(-angle, norm, -faceUnits[f][c].getMidFrontAxis());

        if(norm == faceUnits[f][c].getMidLeftAxis()){
            ML_new = norm_new;
            MU_new = crossUnit(ML_new, MF_new);   
        }
        else if(norm == -faceUnits[f][c].getMidLeftAxis()){
            ML_new = -norm_new;
            MU_new = crossUnit(ML_new, MF_new);  
        }
        else if(norm == faceUnits[f][c].getMidUpAxis()){
            MU_new = norm_new;
            ML_new = crossUnit(MF_new, MU_new);  
        }
        else if(norm == -faceUnits[f][c].getMidUpAxis()){
            MU_new = -norm_new;
            ML_new = crossUnit(MF_new, MU_new);             
        }
    
        point vec_ref = toPoint(faceUnits[face][(dimen*dimen)/2].getMidPoint(), -faceUnits[face][(dimen*dimen)/2].getMidFrontAxis(), len/2);
        point vec_tmp = faceUnits[f][c].getMidPoint()-vec_ref;
        double l_tmp = modulousPoint(vec_tmp);
        point vec_tmp_t = crossUnit(vec_tmp, faceUnits[face][0].getMidFrontAxis());

        vec_tmp = rotateVec(angle, vec_tmp, vec_tmp_t);
        MP_new = toPoint(vec_ref, vec_tmp, l_tmp);

        faceUnits[f][c].setAxes(MU_new, ML_new);
        faceUnits[f][c].setMidPoint(MP_new);
    }
}

// baki
void RubikCubeFrontEnd::redefineFaceUnits(int face, int dir){
    
    int c = dimen*dimen;
    vector<FaceUnit> tmp;
    for(int i=0; i<c; i++) tmp.push_back(faceUnits[face][i]);

    //  FACE REDEFINE

    for(int i=0; i<c; i++){
        int rr,cc;
        rr = i/dimen;
        cc = i%dimen;

        swap(rr, cc);
        if(dir > 0) cc = 2-cc;
        else if(dir < 0) rr = 2-rr;

        int p = rr*dimen+cc;
        faceUnits[face][p] = tmp[i];
    }
    tmp.clear();

    //  ADJACENT FACE REDEFINE
    
    int k = dir/abs(dir);
    for(int i=0; i<(int)adjacentFaces[face].size(); i++){
        int ff,cc;
        ff = adjacentFaces[face][i].first;
        cc = adjacentFaces[face][i].second;
        tmp.push_back(faceUnits[ff][cc]);
    }
    for(int i=0; i<(int)adjacentFaces[face].size(); i++){
        int ff,cc;
        ff = adjacentFaces[face][(i+k*dimen+adjacentFaces[face].size())%adjacentFaces[face].size()].first;
        cc = adjacentFaces[face][(i+k*dimen+adjacentFaces[face].size())%adjacentFaces[face].size()].second;
        faceUnits[ff][cc] = tmp[i];
    }
    isMoving = -1;
    reassingAxes();

    if(isSimulating != 0) simulationLoc++;
}

// baki
void RubikCubeFrontEnd::move(int face, int dist, double angle){

    if( ! (isMoving == -1 || isMoving == face) ) return;

    isMoving = face;
    faceRotate(face, angle);
    faceAdjacentRotate(face, angle);

    point MU, ML, MF;
    MU = faceUnits[face][0].getMidUpAxis();
    ML = faceUnits[face][0].getMidLeftAxis();
    MF = faceUnits[face][0].getMidFrontAxis();

    if(face == 0 && MU == midAxis) isMoving = -1;          //  front
    else if(face == 1 && MU == midAxis) isMoving = -1;          //  right
    else if(face == 2 && MU == midAxis) isMoving = -1;          //  back
    else if(face == 3 && MU == midAxis) isMoving = -1;          //  left
    else if(face == 4 && MU == -midFrontAxis) isMoving = -1;     //  top
    else if(face == 5 && MU == midFrontAxis) isMoving = -1;     //  ground

    else if(face == 0 && MU == -midLeftAxis) redefineFaceUnits(0, 1);
    else if(face == 0 && MU == midLeftAxis) redefineFaceUnits(0, -1);
    else if(face == 1 && MU == -midFrontAxis) redefineFaceUnits(1, 1);
    else if(face == 1 && MU == midFrontAxis) redefineFaceUnits(1, -1);
    else if(face == 2 && MU == midLeftAxis) redefineFaceUnits(2, 1);
    else if(face == 2 && MU == -midLeftAxis) redefineFaceUnits(2, -1);
    else if(face == 3 && MU == midFrontAxis) redefineFaceUnits(3, 1);
    else if(face == 3 && MU == -midFrontAxis) redefineFaceUnits(3, -1);
    else if(face == 4 && MU == -midLeftAxis) redefineFaceUnits(4, 1);
    else if(face == 4 && MU == midLeftAxis) redefineFaceUnits(4, -1);
    else if(face == 5 && MU == -midLeftAxis) redefineFaceUnits(5, 1);
    else if(face == 5 && MU == midLeftAxis) redefineFaceUnits(5, -1);
}

// baki
void RubikCubeFrontEnd::moveF(int dist, double angle){
    if(isSimulating != 0) return ;
    
    if( ! (isMoving.first == -1) ) {
        if(isMoving.first == 0 && isMoving.second == dist) okay;
        else if(isMoving.first == 2 && isMoving.second == dime-dist-1) okay;
    }

    move(0, dist,  angle);
}
void RubikCubeFrontEnd::moveB(int dist, double angle){
    if(isSimulating != 0) return ;
    if(isMoving != -1 && isMoving != 1) return;
    move(2, angle);    
}
void RubikCubeFrontEnd::moveR(int dist, double angle){
    if(isSimulating != 0) return ;
    if(isMoving != -1 && isMoving != 2) return;
    move(1, angle);
}
void RubikCubeFrontEnd::moveL(int dist, double angle){
    if(isSimulating != 0) return ;
    if(isMoving != -1 && isMoving != 3) return;
    move(3, angle);
}
void RubikCubeFrontEnd::moveT(int dist, double angle){
    if(isSimulating != 0) return ;
    if(isMoving != -1 && isMoving != 4) return;
    move(4, angle);
}
void RubikCubeFrontEnd::moveG(int dist, double angle){
    if(isSimulating != 0) return ;
    if(isMoving != -1 && isMoving != 5) return;
    move(5, angle);
}












// baki
void RubikCubeFrontEnd::fillAdjacent(){
    adjacentFaces = new vector< pair<int,int> >[numFaces];

    if(dimen == 3){
        //  face 0
        adjacentFaces[0].push_back(make_pair(1,0));
        adjacentFaces[0].push_back(make_pair(1,3));
        adjacentFaces[0].push_back(make_pair(1,6));
        
        adjacentFaces[0].push_back(make_pair(5,2));
        adjacentFaces[0].push_back(make_pair(5,1));
        adjacentFaces[0].push_back(make_pair(5,0));
        
        adjacentFaces[0].push_back(make_pair(3,8));
        adjacentFaces[0].push_back(make_pair(3,5));
        adjacentFaces[0].push_back(make_pair(3,2));
        
        adjacentFaces[0].push_back(make_pair(4,6));
        adjacentFaces[0].push_back(make_pair(4,7));
        adjacentFaces[0].push_back(make_pair(4,8));
        
        //  face 1
        adjacentFaces[1].push_back(make_pair(0,8));
        adjacentFaces[1].push_back(make_pair(0,5));
        adjacentFaces[1].push_back(make_pair(0,2));
        
        adjacentFaces[1].push_back(make_pair(4,8));
        adjacentFaces[1].push_back(make_pair(4,5));
        adjacentFaces[1].push_back(make_pair(4,2));
    
        adjacentFaces[1].push_back(make_pair(2,0));
        adjacentFaces[1].push_back(make_pair(2,3));
        adjacentFaces[1].push_back(make_pair(2,6));
        
        adjacentFaces[1].push_back(make_pair(5,8));
        adjacentFaces[1].push_back(make_pair(5,5));
        adjacentFaces[1].push_back(make_pair(5,2));
        
        //  face 2
        adjacentFaces[2].push_back(make_pair(1,8));
        adjacentFaces[2].push_back(make_pair(1,5));
        adjacentFaces[2].push_back(make_pair(1,2));
        
        adjacentFaces[2].push_back(make_pair(4,2));
        adjacentFaces[2].push_back(make_pair(4,1));
        adjacentFaces[2].push_back(make_pair(4,0));
    
        adjacentFaces[2].push_back(make_pair(3,0));
        adjacentFaces[2].push_back(make_pair(3,3));
        adjacentFaces[2].push_back(make_pair(3,6));
        
        adjacentFaces[2].push_back(make_pair(5,6));
        adjacentFaces[2].push_back(make_pair(5,7));
        adjacentFaces[2].push_back(make_pair(5,8));
        
        //  face 3
        adjacentFaces[3].push_back(make_pair(0,0));
        adjacentFaces[3].push_back(make_pair(0,3));
        adjacentFaces[3].push_back(make_pair(0,6));
        
        adjacentFaces[3].push_back(make_pair(5,0));
        adjacentFaces[3].push_back(make_pair(5,3));
        adjacentFaces[3].push_back(make_pair(5,6));
    
        adjacentFaces[3].push_back(make_pair(2,8));
        adjacentFaces[3].push_back(make_pair(2,5));
        adjacentFaces[3].push_back(make_pair(2,2));
        
        adjacentFaces[3].push_back(make_pair(4,0));
        adjacentFaces[3].push_back(make_pair(4,3));
        adjacentFaces[3].push_back(make_pair(4,6));
        
        //  face 4
        adjacentFaces[4].push_back(make_pair(0,2));
        adjacentFaces[4].push_back(make_pair(0,1));
        adjacentFaces[4].push_back(make_pair(0,0));
    
        adjacentFaces[4].push_back(make_pair(3,2));
        adjacentFaces[4].push_back(make_pair(3,1));
        adjacentFaces[4].push_back(make_pair(3,0));
    
        adjacentFaces[4].push_back(make_pair(2,2));
        adjacentFaces[4].push_back(make_pair(2,1));
        adjacentFaces[4].push_back(make_pair(2,0));
        
        adjacentFaces[4].push_back(make_pair(1,2));
        adjacentFaces[4].push_back(make_pair(1,1));
        adjacentFaces[4].push_back(make_pair(1,0));
        
        //  face 5
        adjacentFaces[5].push_back(make_pair(0,6));
        adjacentFaces[5].push_back(make_pair(0,7));
        adjacentFaces[5].push_back(make_pair(0,8));
        
        adjacentFaces[5].push_back(make_pair(1,6));
        adjacentFaces[5].push_back(make_pair(1,7));
        adjacentFaces[5].push_back(make_pair(1,8));
    
        adjacentFaces[5].push_back(make_pair(2,6));
        adjacentFaces[5].push_back(make_pair(2,7));
        adjacentFaces[5].push_back(make_pair(2,8));
    
        adjacentFaces[5].push_back(make_pair(3,6));
        adjacentFaces[5].push_back(make_pair(3,7));
        adjacentFaces[5].push_back(make_pair(3,8));
    }
}

void RubikCubeFrontEnd::reassignAxes(){
    
    int c = dimen*dimen;
    for(int i=0; i<numFaces; i++){
    
        point MU, ML, MF;
        
        if(i == 0) MU = midAxis, ML = midLeftAxis;          //  front
        else if(i == 1) MU = midAxis, ML = midFrontAxis;    //  right
        else if(i == 2) MU = midAxis, ML = -midLeftAxis;    //  back
        else if(i == 3) MU = midAxis, ML = -midFrontAxis;    //  left
        else if(i == 4) MU = -midFrontAxis, ML = midLeftAxis;    //  top
        else if(i == 5) MU = midFrontAxis, ML = midLeftAxis;    //  ground

        for(int j=0; j<c; j++) faceUnits[i][j].setAxes(MU, ML);
    }
}

// baki
void RubikCubeFrontEnd::drawExtraFaces(){
    //  middle
    point tempMid[6] = { colorMap[6], colorMap[6], colorMap[6], colorMap[6], colorMap[6], colorMap[6] };
    drawCube(len/2, midPoint, midLeftAxis, midFrontAxis, tempMid);

    int c = dimen*dimen;
    for(int i=0; i<numFaces; i++){
        for(int j=0; j<c; j++){
            // back
            drawSquare(len/2, toPoint(faceUnits[i][j].getMidPoint(), -faceUnits[i][j].getMidFrontAxis(), len), faceUnits[i][j].getMidUpAxis(), faceUnits[i][j].getMidLeftAxis(), colorMap[6]);
            
            // down, up
            if(j<6){
                point temp_MP = toPoint(faceUnits[i][j].getMidPoint(), -faceUnits[i][j].getMidUpAxis(), len/2);
                temp_MP = toPoint(temp_MP, -faceUnits[i][j].getMidFrontAxis(), len/2);
                drawSquare(len/2, temp_MP, faceUnits[i][j].getMidFrontAxis(), faceUnits[i][j].getMidLeftAxis(), colorMap[6]);
            }
            if(j>=3){
                point temp_MP = toPoint(faceUnits[i][j].getMidPoint(), faceUnits[i][j].getMidUpAxis(), len/2);
                temp_MP = toPoint(temp_MP, -faceUnits[i][j].getMidFrontAxis(), len/2);
                drawSquare(len/2, temp_MP, faceUnits[i][j].getMidFrontAxis(), faceUnits[i][j].getMidLeftAxis(), colorMap[6]);
            }

            // right, left
            if(j % dimen == 0 || j % dimen == 1){
                point temp_MP = toPoint(faceUnits[i][j].getMidPoint(), -faceUnits[i][j].getMidLeftAxis(), len/2);
                temp_MP = toPoint(temp_MP, -faceUnits[i][j].getMidFrontAxis(), len/2);
                drawSquare(len/2, temp_MP, faceUnits[i][j].getMidFrontAxis(), faceUnits[i][j].getMidUpAxis(), colorMap[6]);
            }
            if(j % dimen == 1 || j % dimen == 2){
                point temp_MP = toPoint(faceUnits[i][j].getMidPoint(), faceUnits[i][j].getMidLeftAxis(), len/2);
                temp_MP = toPoint(temp_MP, -faceUnits[i][j].getMidFrontAxis(), len/2);
                drawSquare(len/2, temp_MP, faceUnits[i][j].getMidFrontAxis(), faceUnits[i][j].getMidUpAxis(), colorMap[6]);
            }
        }
    }
}

void RubikCubeFrontEnd::simulateAStep(){
    if(isSimulating == 0) return;

    int l = simMoves.size();
    if(simulationLoc >= l){
        isMoving = make_pair(-1, -1);
        isSimulating = 0;
        simulationLoc = -1;
        simMoves.clear();
        simulationSpeed = 0;
        return ;
    }

    int i = simulationLoc;

    for(int j=0; j<numFaces; j++){
        if(simMoves[i].first == faceMapForward[j]){
            move(j, simMoves[i].second, simulationSpeed);
            break;
        }
        else if(simMoves[i].first == faceMapBackward[j]){
            move(j, simMoves[i].second, -simulationSpeed);
            break;
        }
    }
}



//  baki
//  desc -> front, right, back, left, top, ground order
RubikCubeFrontEnd::RubikCubeFrontEnd(int dimen, double len, double offset, bool printAxis, bool printEachAxis, point axisColor,
                    point midPoint, point midAxis, point midLeftAxis, 
                    int **desc, point *colorMap){
    this->isMoving = make_pair(-1, -1);
    this->isSimulating = 0;
    this->simulationLoc = -1;
    this->simMoves = vector<pair<char, int> >();
    this->simulationSpeed = 0;
    this->numFaces = 6;
    this->dimen = dimen;
    this->printAxis = printAxis;
    this->printEachAxis = printEachAxis;
    this->len = len;
    this->offset = offset;
    this->midPoint = midPoint;
    this->midAxis = unitPoint(midAxis);
    this->midLeftAxis = unitPoint(midLeftAxis);
    this->midFrontAxis = crossUnit(midAxis, midLeftAxis);
    this->axisColor = axisColor;
    this->colorMap = colorMap;
    
    int c = dimen*dimen;
    faceUnits = new FaceUnit*[numFaces];
    for(int i=0; i<numFaces; i++){
        faceUnits[i] = new FaceUnit[c];
        point MU, ML, MF, MP;
        
        if(i == 0) MU = this->midAxis, ML = this->midLeftAxis;          //  front
        else if(i == 1) MU = this->midAxis, ML = this->midFrontAxis;    //  right
        else if(i == 2) MU = this->midAxis, ML = -this->midLeftAxis;    //  back
        else if(i == 3) MU = this->midAxis, ML = -this->midFrontAxis;    //  left
        else if(i == 4) MU = -this->midFrontAxis, ML = this->midLeftAxis;    //  top
        else if(i == 5) MU = this->midFrontAxis, ML = this->midLeftAxis;    //  ground
        MF = crossUnit(MU, ML);

        for(int j=0; j<c; j++){
            point distVec;
            double len_p;

            if(j == 0) distVec = unitPoint(MU+ML+MF), len_p = sqrt(3)*(len+offset);
            else if(j == 1) distVec = unitPoint(MU+MF), len_p = sqrt(2)*(len+offset);
            else if(j == 2) distVec = unitPoint(MU-ML+MF), len_p = sqrt(3)*(len+offset);
            else if(j == 3) distVec = unitPoint(ML+MF), len_p = sqrt(2)*(len+offset);
            else if(j == 4) distVec = unitPoint(MF), len_p = (len+offset);
            else if(j == 5) distVec = unitPoint(-ML+MF), len_p = sqrt(2)*(len+offset);
            else if(j == 6) distVec = unitPoint(-MU+ML+MF), len_p = sqrt(3)*(len+offset);
            else if(j == 7) distVec = unitPoint(-MU+MF), len_p = sqrt(2)*(len+offset);
            else if(j == 8) distVec = unitPoint(-MU-ML+MF), len_p = sqrt(3)*(len+offset);
            
            MP = toPoint( toPoint(this->midPoint, distVec, len_p), MF, len/2);
            faceUnits[i][j] = FaceUnit(len, MP, MU, ML, axisColor, desc[i][j], colorMap[desc[i][j]], printEachAxis);
        }
    }
    fillAdjacent();
}

RubikCubeFrontEnd::RubikCubeFrontEnd(){
    isMoving = make_pair(-1, -1);
    isSimulating = 0;
    simulationLoc = -1;
    simMoves = vector<pair<char, int> >();
    simulationSpeed = 0;
    numFaces = 6;
    dimen = 1;
    faceUnits = new FaceUnit*[numFaces];
    for(int i=0; i<numFaces; i++) faceUnits[i] = new FaceUnit[dimen*dimen];

    printAxis = false;
    printEachAxis = false;
    len = 0;
    offset = 0;
    midPoint = point(0,0,0);
    midAxis = point(0,0,0);
    midLeftAxis = point(0,0,0);
    midFrontAxis = point(0,0,0);
    axisColor = point(0,0,0);
    colorMap = new point[7];

    fillAdjacent();
}


RubikCubeFrontEnd::~RubikCubeFrontEnd(){
    for(int i=0; i<numFaces; i++) delete[] faceUnits[i];
    delete[] faceUnits;

    for(int i=0; i<numFaces; i++){
        for(int j=0; j<dimen; j++)
            adjacentFaces[i][j].clear();
        delete[] adjacentFaces[i];
    }
    delete[] adjacentFaces;

    simMoves.clear();
    delete[] colorMap;
}
void RubikCubeFrontEnd::drawAxis(){
    if( !printAxis ) return;

    double len_prime = 3*sqrt(3)*(len+offset);
    drawLine(midAxis, midPoint, axisColor, len_prime);
    drawLine(midLeftAxis, midPoint, axisColor, len_prime);
    drawLine(midFrontAxis, midPoint, axisColor, len_prime);
}
void RubikCubeFrontEnd::drawEachAxis(){
    if( !printEachAxis ) return;
    for(int i=0; i<numFaces; i++)
        for(int j=0; j<dimen*dimen; j++) faceUnits[i][j].setPrintAxis(printEachAxis);
}
void RubikCubeFrontEnd::drawRubikCube(){
    drawAxis();
    drawEachAxis();
    simulateAStep();

    for(int i=0; i<numFaces; i++)
        for(int j=0; j<dimen*dimen; j++) 
            faceUnits[i][j].drawFaceUnit();
    drawExtraFaces();
}

FaceUnit** RubikCubeFrontEnd::getFaceColor() { return faceUnits; }
pair<int, int> RubikCubeFrontEnd::getIsMoving() { return isMoving; }
int RubikCubeFrontEnd::getIsSimulating() { return isSimulating; }
int RubikCubeFrontEnd::getSimulationLoc() { return simulationLoc; }
vector<pair<char, int> > RubikCubeFrontEnd::getSimMoves() { return simMoves; }
double RubikCubeFrontEnd::getSimulationSpeed() { return simulationSpeed; }
int RubikCubeFrontEnd::getNumFaces() { return numFaces; }
int RubikCubeFrontEnd::getDimen() { return dimen; }
bool RubikCubeFrontEnd::getPrintAxis() { return printAxis; }
bool RubikCubeFrontEnd::getPrintEachAxis() { return printEachAxis; }
double RubikCubeFrontEnd::getLen() { return len; }
double RubikCubeFrontEnd::getOffset() { return offset; }
point RubikCubeFrontEnd::getMidPoint() { return midPoint; }
point RubikCubeFrontEnd::getMidAxis() { return midAxis; }
point RubikCubeFrontEnd::getMidLeftAxis() { return midLeftAxis; }
point RubikCubeFrontEnd::getMidFrontAxis() { return midFrontAxis; }
point RubikCubeFrontEnd::getAxisColor() { return axisColor; }
point* RubikCubeFrontEnd::getColorMap() { return colorMap; }
vector<pair<int,int> >** RubikCubeFrontEnd::getAdjacent() { return adjacentFaces; }

void RubikCubeFrontEnd::setFaceUnits(FaceUnit **bleh) { faceUnits = bleh; }
void RubikCubeFrontEnd::setIsMoving(pair<int, int> bleh) { 
    isMoving.first = bleh.first;
    isMoving.second = bleh.second; 
}
void RubikCubeFrontEnd::setIsSimulating(int bleh) { isSimulating = bleh; }
void RubikCubeFrontEnd::setSimulationLoc(int bleh) { simulationLoc = bleh; }
void RubikCubeFrontEnd::setSimMoves(vector<pair<char, int> > bleh) { simMoves = bleh; }
void RubikCubeFrontEnd::setSimulationSpeed(double bleh) { simulationSpeed = bleh; }
void RubikCubeFrontEnd::setDimen(int bleh) { dimen = bleh; }
void RubikCubeFrontEnd::setPrintAxis(bool bleh) { printAxis = bleh; }
void RubikCubeFrontEnd::setPrintEachAxis(bool bleh) { printEachAxis = bleh; }
void RubikCubeFrontEnd::setLen(double bleh) { len = bleh; }
void RubikCubeFrontEnd::setOffset(double bleh) { offset = bleh; }
void RubikCubeFrontEnd::setMidPoint(point bleh) { midPoint = bleh; }
void RubikCubeFrontEnd::setMidAxis(point bleh) { 
    midAxis = unitPoint(bleh);
    midFrontAxis = crossUnit(midAxis, midLeftAxis);
}
void RubikCubeFrontEnd::setMidLeftAxis(point bleh) { 
    midLeftAxis = unitPoint(bleh); 
    midFrontAxis = crossUnit(midAxis, midLeftAxis);
}
void RubikCubeFrontEnd::setAxes(point midAxis, point midLeftAxis) { 
    this->midAxis = unitPoint(midAxis); 
    this->midLeftAxis = unitPoint(midLeftAxis);
    this->midFrontAxis = crossUnit(midAxis, midLeftAxis);
}
void RubikCubeFrontEnd::setAxisColor(point bleh) { axisColor = bleh; }
void RubikCubeFrontEnd::setColorMap(point *bleh) { colorMap = bleh; }

void RubikCubeFrontEnd::print(){
    printf("\n");

    //  TOP FACE
    for(int i=0; i<dimen; i++){
        for(int j=0; j<dimen; j++) printf(" ");
        printf(" | ");
        int j=dimen*i;
        for(int k=0; k<dimen; k++) printf("%d", faceUnits[4][j+k].getColorMap());
        printf(" |\n");
    }
    for(int i=0; i<dimen*5; i++) printf("-");
    printf("\n");

    //  LEFT, FRONT, RIGHT, BACK FACE
    for(int i=0; i<dimen; i++){
        int j=dimen*i;
        for(int k=0; k<dimen; k++) printf("%d", faceUnits[3][j+k].getColorMap());
        printf(" | ");
        for(int k=0; k<dimen; k++) printf("%d", faceUnits[0][j+k].getColorMap());
        printf(" | ");
        for(int k=0; k<dimen; k++) printf("%d", faceUnits[1][j+k].getColorMap());
        printf(" | ");
        for(int k=0; k<dimen; k++) printf("%d", faceUnits[2][j+k].getColorMap());
        printf("\n");
    }
    for(int i=0; i<dimen*5; i++) printf("-");
    printf("\n");
    
    //  BOTTOM FACE
    for(int i=0; i<dimen; i++){
        for(int j=0; j<dimen; j++) printf(" ");
        printf(" | ");
        int j=dimen*i;
        for(int k=0; k<dimen; k++) printf("%d", faceUnits[5][j+k].getColorMap());
        printf(" |\n");
    }
    printf("\n");
    printf("ColorMaps: \n");
    for(int i=0; i<numFaces; i++) printf("color %d -> (%lf, %lf, %lf)\n", i, colorMap[i].x, colorMap[i].y, colorMap[i].z);

    printf("\n\n");
}

RubikCubeBackEnd RubikCubeFrontEnd::makeDummy(){
    int n = dimen;
    int **top, **ground, **left, **right, **front, **back;
    top = new int*[n];
    ground = new int*[n];
    left = new int*[n];
    right = new int*[n];
    front = new int*[n];
    back = new int*[n];
    for(int i=0; i<n; i++){
        top[i] = new int[n];
        ground[i] = new int[n];
        left[i] = new int[n];
        right[i] = new int[n];
        front[i] = new int[n];
        back[i] = new int[n];

        int j=dimen*i;
        for(int k=0; k<n; k++) {
            top[i][k] = faceUnits[4][j+k].getColorMap();
            ground[i][k] = faceUnits[5][j+k].getColorMap();
            left[i][k] = faceUnits[3][j+k].getColorMap();
            right[i][k] = faceUnits[1][j+k].getColorMap();
            front[i][k] = faceUnits[0][j+k].getColorMap();
            back[i][k] = faceUnits[2][j+k].getColorMap();
        }
    }

    return RubikCubeBackEnd(n, top, ground, left, right, front, back);
}






int RubikCubeFrontEnd::anglePlusMinus(){
    if(isMoving.first == -1) return 1;

    if(isMoving < 4){
        point ff = crossUnit(faceUnits[isMoving][0].getMidUpAxis(), midAxis);
        if( ff == faceUnits[isMoving][0].getMidFrontAxis() ) return 1;
        else return -1;
    }
    else if(isMoving == 4){
        point ff = crossUnit(faceUnits[isMoving][0].getMidUpAxis(), -midFrontAxis);
        if( ff == faceUnits[isMoving][0].getMidFrontAxis() ) return 1;
        else return -1;
    }
    else if(isMoving == 5){
        point ff = crossUnit(faceUnits[isMoving][0].getMidUpAxis(), midFrontAxis);
        if( ff == faceUnits[isMoving][0].getMidFrontAxis() ) return 1;
        else return -1;
    }
    return 0;
}

void RubikCubeFrontEnd::solve(double angVel){
    if(isSimulating != 0) return ;
    
    vector<pair<char, int> > moves;
    if(isMoving.first != -1){
        char c;
        int dist, dir;

        if(anglePlusMinus() == 1) c = faceMapForward[isMoving.first], dist = isMoving.second, dir = 1;
        else if(anglePlusMinus() == -1) c = faceMapBackward[isMoving.first], dist = isMoving.second, dir = -1;

        vector<pair<char, int> > tmp;
        moves.push_back(make_pair(c, dist));

        if(c == 'F' || c == 'f') tmp = makeDummy().moveF(dir, dist).solve();
        else if(c == 'R' || c == 'r') tmp = makeDummy().moveR(dir, dist).solve();
        else if(c == 'B' || c == 'b') tmp = makeDummy().moveB(dir, dist).solve();
        else if(c == 'L' || c == 'l') tmp = makeDummy().moveL(dir, dist).solve();
        else if(c == 'T' || c == 't') tmp = makeDummy().moveT(dir, dist).solve();
        else if(c == 'G' || c == 'g') tmp = makeDummy().moveG(dir, dist).solve();

        moves.insert( moves.end(), tmp.begin(), tmp.end() );
    }
    else moves = makeDummy().solve();
    simulateMoves(moves, angVel);
}

void RubikCubeFrontEnd::simulateMoves(vector<pair<char, int> > moves, double angVel){
    isSimulating = 1;
    simulationLoc = 0;
    simMoves = moves;
    simulationSpeed = angVel;
}



#endif