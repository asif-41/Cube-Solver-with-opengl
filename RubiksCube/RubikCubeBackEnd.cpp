#ifndef _RUBIK_CUBE_BACK_END_CPP_
#define _RUBIK_CUBE_BACK_END_CPP_

#include <stdio.h>
#include <vector>

#include "openGL_custom_func.h"
#include "openGL_custom_func.cpp"

#include "RubikCubeBackEnd.h"
using namespace std;


vector<pair<char, int> > RubikCubeBackEnd::solve(){
    vector<pair<char, int> > moves;

    moves.push_back( make_pair('F', 0) );
    moves.push_back( make_pair('R', 0) );
    moves.push_back( make_pair('B', 0) );
    moves.push_back( make_pair('L', 0) );
    moves.push_back( make_pair('T', 0) );
    moves.push_back( make_pair('G', 0) );
    
    moves.push_back( make_pair('f', 0) );
    moves.push_back( make_pair('r', 0) );
    moves.push_back( make_pair('b', 0) );
    moves.push_back( make_pair('l', 0) );
    moves.push_back( make_pair('t', 0) );
    moves.push_back( make_pair('g', 0) );

    simulateMoves(moves).print();
    return moves;
}



RubikCubeBackEnd RubikCubeBackEnd::simulateMoves(vector<pair<char, int> > moves){
    int l = moves.size();
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);
    
    for(int i=0; i<l; i++){
        if(moves[i].first == 'F') ret = ret.moveF(1, moves[i].second);
        else if(moves[i].first == 'B') ret = ret.moveB(1, moves[i].second);
        else if(moves[i].first == 'L') ret = ret.moveL(1, moves[i].second);
        else if(moves[i].first == 'R') ret = ret.moveR(1, moves[i].second);
        else if(moves[i].first == 'T') ret = ret.moveT(1, moves[i].second);
        else if(moves[i].first == 'G') ret = ret.moveG(1, moves[i].second);

        else if(moves[i].first == 'f') ret = ret.moveF(-1, moves[i].second);
        else if(moves[i].first == 'b') ret = ret.moveB(-1, moves[i].second);
        else if(moves[i].first == 'l') ret = ret.moveL(-1, moves[i].second);
        else if(moves[i].first == 'r') ret = ret.moveR(-1, moves[i].second);
        else if(moves[i].first == 't') ret = ret.moveT(-1, moves[i].second);
        else if(moves[i].first == 'g') ret = ret.moveG(-1, moves[i].second);
    }
    return ret;
}

RubikCubeBackEnd RubikCubeBackEnd::moveF(int dir, int dist){
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);

    for(int i=0; i<n; i++){
        if(dir>0){
            ret.top[n-1 -dist][i] = left[n-1-i][n-1 -dist];
            ret.right[i][dist] = top[n-1 -dist][i];
            ret.ground[dist][i] = right[n-1-i][dist];
            ret.left[i][n-1 -dist] = ground[dist][i];
        }
        else if(dir<0){
            ret.top[n-1 -dist][i] = right[i][dist];
            ret.left[i][n-1 -dist] = top[n-1 -dist][n-1-i];
            ret.ground[dist][i] = left[i][n-1 -dist];
            ret.right[i][dist] = ground[dist][n-1-i];
        }
    }

    //  front face change
    if(dist == 0){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir>0) ret.front[j][2-i] = front[i][j];
                else if(dir<0) ret.front[2-j][i] = front[i][j];
            }
        }
    }
    else if(dist == n-1){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir<0) ret.back[j][2-i] = back[i][j];
                else if(dir>0) ret.back[2-j][i] = back[i][j];
            }
        }
    }
    
    return ret;
}
RubikCubeBackEnd RubikCubeBackEnd::moveR(int dir, int dist){
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);
    for(int i=0; i<n; i++){
        if(dir>0){
            ret.top[i][n-1 -dist] = front[i][n-1 -dist];
            ret.back[i][dist] = top[n-1-i][n-1 -dist];
            ret.ground[i][n-1 -dist] = back[n-1-i][dist];
            ret.front[i][n-1 -dist] = ground[i][n-1 -dist];
        }
        else if(dir<0){
            ret.top[i][n-1 -dist] = back[n-1-i][dist];
            ret.front[i][n-1 -dist] = top[i][n-1 -dist];
            ret.ground[i][n-1 -dist] = front[i][n-1 -dist];
            ret.back[i][dist] = ground[n-1-i][n-1 -dist];
        }
    }

    //  right face change
    if(dist == 0){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir>0) ret.right[j][2-i] = right[i][j];
                else if(dir<0) ret.right[2-j][i] = right[i][j];
            }
        }
    }
    else if(dist == n-1){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir<0) ret.left[j][2-i] = left[i][j];
                else if(dir>0) ret.left[2-j][i] = left[i][j];
            }
        }
    }

    return ret;
}
RubikCubeBackEnd RubikCubeBackEnd::moveL(int dir, int dist){
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);
    for(int i=0; i<n; i++){
        if(dir>0){
            ret.front[i][dist] = top[i][dist];
            ret.ground[i][dist] = front[i][dist];
            ret.back[i][n-1 -dist] = ground[n-1-i][dist];
            ret.top[i][dist] = back[n-1-i][n-1 -dist];
        }
        else if(dir<0){
            ret.front[i][dist] = ground[i][dist];
            ret.top[i][dist] = front[i][dist];
            ret.back[i][n-1 -dist] = top[n-1-i][dist];
            ret.ground[i][dist] = back[n-1-i][n-1 -dist];
        }
    }

    //  left face change
    if(dist == 0){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir>0) ret.left[j][2-i] = left[i][j];
                else if(dir<0) ret.left[2-j][i] = left[i][j];
            }
        }
    }
    else if(dist == n-1){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir<0) ret.right[j][2-i] = right[i][j];
                else if(dir>0) ret.right[2-j][i] = right[i][j];
            }
        }
    }

    return ret;
}
RubikCubeBackEnd RubikCubeBackEnd::moveT(int dir, int dist){
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);
    for(int i=0; i<n; i++){
        if(dir>0){
            ret.front[dist][i] = right[dist][i];
            ret.left[dist][i] = front[dist][i];
            ret.back[dist][i] = left[dist][i];
            ret.right[dist][i] = back[dist][i];
        }
        else if(dir<0){
            ret.front[dist][i] = left[dist][i];
            ret.right[dist][i] = front[dist][i];
            ret.back[dist][i] = right[dist][i];
            ret.left[dist][i] = back[dist][i];
        }
    }

    //  top face change
    if(dist == 0){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir>0) ret.top[j][2-i] = top[i][j];
                else if(dir<0) ret.top[2-j][i] = top[i][j];
            }
        }        
    }
    else if(dist == n-1){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir<0) ret.ground[j][2-i] = ground[i][j];
                else if(dir>0) ret.ground[2-j][i] = ground[i][j];
            }
        }        
    }

    return ret;
}
RubikCubeBackEnd RubikCubeBackEnd::moveG(int dir, int dist){
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);

    for(int i=0; i<n; i++){
        if(dir>0){
            ret.front[n-1 -dist][i] = left[n-1 -dist][i];
            ret.right[n-1 -dist][i] = front[n-1 -dist][i];
            ret.back[n-1 -dist][i] = right[n-1 -dist][i];
            ret.left[n-1 -dist][i] = back[n-1 -dist][i];
        }
        else if(dir<0){
            ret.front[n-1 -dist][i] = right[n-1 -dist][i];
            ret.left[n-1 -dist][i] = front[n-1 -dist][i];
            ret.back[n-1 -dist][i] = left[n-1 -dist][i];
            ret.right[n-1 -dist][i] = back[n-1 -dist][i];
        }
    }

    //  ground face change
    if(dist == 0){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir>0) ret.ground[j][2-i] = ground[i][j];
                else if(dir<0) ret.ground[2-j][i] = ground[i][j];
            }
        }
    }
    else if(dist == n-1){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir<0) ret.top[j][2-i] = top[i][j];
                else if(dir>0) ret.top[2-j][i] = top[i][j];
            }
        }
    }

    return ret;
}
RubikCubeBackEnd RubikCubeBackEnd::moveB(int dir, int dist){
    RubikCubeBackEnd ret = RubikCubeBackEnd(n, top, ground, left, right, front, back);

    for(int i=0; i<n; i++){
        if(dir>0){
            ret.top[dist][i] = right[i][n-1 -dist];
            ret.left[i][dist] = top[dist][n-1-i];
            ret.ground[n-1 -dist][i] = left[i][dist];
            ret.right[i][n-1 -dist] = ground[n-1 -dist][n-1-i];
        }
        else if(dir<0){
            ret.top[dist][i] = left[n-1-i][dist];
            ret.right[i][n-1 -dist] = top[dist][i];
            ret.ground[n-1 -dist][i] = right[n-1-i][n-1 -dist];
            ret.left[i][dist] = ground[n-1 -dist][i];
        }
    }

    //  back face change
    if(dist == 0){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir>0) ret.back[j][2-i] = back[i][j];
                else if(dir<0) ret.back[2-j][i] = back[i][j];
            }
        }
    }
    else if(dist == n-1){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dir<0) ret.front[j][2-i] = front[i][j];
                else if(dir>0) ret.front[2-j][i] = front[i][j];
            }
        }
    }

    return ret;
}

void RubikCubeBackEnd::print(){
    
    printf("\n");

    //  TOP FACE
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++) printf(" ");
        printf(" | ");
        for(int k=0; k<n; k++) printf("%d", top[i][k]);
        printf(" |\n");
    }
    for(int i=0; i<n*5; i++) printf("-");
    printf("\n");

    //  LEFT, FRONT, RIGHT, BACK FACE
    for(int i=0; i<n; i++){
        for(int k=0; k<n; k++) printf("%d", left[i][k]);
        printf(" | ");
        for(int k=0; k<n; k++) printf("%d", front[i][k]);
        printf(" | ");
        for(int k=0; k<n; k++) printf("%d", right[i][k]);
        printf(" | ");
        for(int k=0; k<n; k++) printf("%d", back[i][k]);
        printf("\n");
    }
    for(int i=0; i<n*5; i++) printf("-");
    printf("\n");
    
    //  BOTTOM FACE
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++) printf(" ");
        printf(" | ");
        for(int k=0; k<n; k++) printf("%d", ground[i][k]);
        printf(" |\n");
    }
    printf("\n");

    printf("\n\n");
}




RubikCubeBackEnd::RubikCubeBackEnd() {
    n = 0;
    top = NULL;
    ground = NULL;
    left = NULL;
    right = NULL;
    front = NULL;
    back = NULL;
}
RubikCubeBackEnd::RubikCubeBackEnd(int n){
    this->n = n;
    top = new int*[n];
    left = new int*[n];
    front = new int*[n];
    right = new int*[n];
    back = new int*[n];
    ground = new int*[n];
    for(int i=0; i<n; i++){
        top[i] = new int[n];
        left[i] = new int[n];
        front[i] = new int[n];
        right[i] = new int[n];
        back[i] = new int[n];
        ground[i] = new int[n];
    }
}
RubikCubeBackEnd::RubikCubeBackEnd(int n, int **top, int **ground, int **left, int **right, int **front, int **back){
    this->n = n;
    this->top = new int*[n];
    this->left = new int*[n];
    this->front = new int*[n];
    this->right = new int*[n];
    this->back = new int*[n];
    this->ground = new int*[n];
    for(int i=0; i<n; i++){
        this->top[i] = new int[n];
        this->left[i] = new int[n];
        this->front[i] = new int[n];
        this->right[i] = new int[n];
        this->back[i] = new int[n];
        this->ground[i] = new int[n];
        for(int k=0; k<n; k++) {
            this->top[i][k] = top[i][k];
            this->ground[i][k] = ground[i][k];
            this->left[i][k] = left[i][k];
            this->right[i][k] = right[i][k];
            this->front[i][k] = front[i][k];
            this->back[i][k] = back[i][k];
        }
    }
}
RubikCubeBackEnd::~RubikCubeBackEnd(){
    for(int i=0; i<n; i++){
        delete[] top[i];
        delete[] left[i];
        delete[] front[i];
        delete[] right[i];
        delete[] back[i];
        delete[] ground[i];
    }
    delete[] top;
    delete[] left;
    delete[] front;
    delete[] right;
    delete[] back;
    delete[] ground;
}

RubikCubeBackEnd::RubikCubeBackEnd(const RubikCubeBackEnd &dummy){
    this->n = dummy.n;
    this->top = new int*[n];
    this->left = new int*[n];
    this->front = new int*[n];
    this->right = new int*[n];
    this->back = new int*[n];
    this->ground = new int*[n];
    for(int i=0; i<n; i++){
        this->top[i] = new int[n];
        this->left[i] = new int[n];
        this->front[i] = new int[n];
        this->right[i] = new int[n];
        this->back[i] = new int[n];
        this->ground[i] = new int[n];
        for(int k=0; k<n; k++) {
            this->top[i][k] = dummy.top[i][k];
            this->ground[i][k] = dummy.ground[i][k];
            this->left[i][k] = dummy.left[i][k];
            this->right[i][k] = dummy.right[i][k];
            this->front[i][k] = dummy.front[i][k];
            this->back[i][k] = dummy.back[i][k];
        }
    }
}
RubikCubeBackEnd& RubikCubeBackEnd::operator=(const RubikCubeBackEnd &dummy){
    this->n = dummy.n;
    this->top = new int*[n];
    this->left = new int*[n];
    this->front = new int*[n];
    this->right = new int*[n];
    this->back = new int*[n];
    this->ground = new int*[n];
    for(int i=0; i<n; i++){
        this->top[i] = new int[n];
        this->left[i] = new int[n];
        this->front[i] = new int[n];
        this->right[i] = new int[n];
        this->back[i] = new int[n];
        this->ground[i] = new int[n];
        for(int k=0; k<n; k++) {
            this->top[i][k] = dummy.top[i][k];
            this->ground[i][k] = dummy.ground[i][k];
            this->left[i][k] = dummy.left[i][k];
            this->right[i][k] = dummy.right[i][k];
            this->front[i][k] = dummy.front[i][k];
            this->back[i][k] = dummy.back[i][k];
        }
    }
    return *this;
}

void RubikCubeBackEnd::setN(int bleh) { n = bleh; }
void RubikCubeBackEnd::setTop(int **bleh) { top = bleh; }
void RubikCubeBackEnd::setGround(int **bleh) { ground = bleh; }
void RubikCubeBackEnd::setLeft(int **bleh) { left = bleh; }
void RubikCubeBackEnd::setRight(int **bleh) { right = bleh; }
void RubikCubeBackEnd::setFront(int **bleh) { front = bleh; }
void RubikCubeBackEnd::setBack(int **bleh) { back = bleh; }

int RubikCubeBackEnd::getN() { return n; }
int** RubikCubeBackEnd::getTop() { return top; }
int** RubikCubeBackEnd::getGround() { return ground; }
int** RubikCubeBackEnd::getLeft() { return left; }
int** RubikCubeBackEnd::getRight() { return right; }
int** RubikCubeBackEnd::getFront() { return front; }
int** RubikCubeBackEnd::getBack() { return back; }


#endif