#ifndef _RUBIK_CUBE_BACK_END_H_
#define _RUBIK_CUBE_BACK_END_H_

#include <vector>

class RubikCubeBackEnd{
    int n;
    int **top, **ground, **left, **right, **front, **back;

public:
    RubikCubeBackEnd();
    RubikCubeBackEnd(int n);
    RubikCubeBackEnd(int n, int **top, int **ground, int **left, int **right, int **front, int **back);
    ~RubikCubeBackEnd();

    RubikCubeBackEnd(const RubikCubeBackEnd &dummy);
    RubikCubeBackEnd& operator=(const RubikCubeBackEnd &dummy);

    void print();
    RubikCubeBackEnd simulateMoves(vector<pair<char, int> >);

    RubikCubeBackEnd moveF(int dir, int dist);
    RubikCubeBackEnd moveB(int dir, int dist);
    RubikCubeBackEnd moveR(int dir, int dist);
    RubikCubeBackEnd moveL(int dir, int dist);
    RubikCubeBackEnd moveT(int dir, int dist);
    RubikCubeBackEnd moveG(int dir, int dist);

    vector<pair<char,int> > solve();

    void setN(int bleh);
    void setTop(int **bleh);
    void setGround(int **bleh);
    void setLeft(int **bleh);
    void setRight(int **bleh);
    void setFront(int **bleh);
    void setBack(int **bleh);

    int getN();
    int** getTop();
    int** getGround();
    int** getLeft();
    int** getRight();
    int** getFront();
    int** getBack();
};

#endif