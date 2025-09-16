#pragma once
#include <vector>
#include <string>

class Blocks {
public:
    // 생성자: 특정 블록 타입(0~6)과 회전 상태(0~3)로 블록을 초기화합니다.
    Blocks(int type, int rotation);

    // 현재 블록의 모양(4x4)을 반환합니다.
    std::vector<std::string> getShape();

    // 블록 종류 (0=I, 1=O, 2=T, 3=L, 4=J, 5=S, 6=Z)
    int type;
    // 블록 회전 상태 (0, 1, 2, 3)
    int rotation;

    // 보드에서의 블록 위치 (왼쪽 위 기준)
    int x = 0;
    int y = 0;

private:
    // 모든 블록의 모든 회전 형태를 저장하는 정적(static) 데이터
    // 구조: allShapes[블록종류][회전상태] -> 4x4 모양(vector<string>)
    static const std::vector<std::vector<std::vector<std::string>>> allShapes;
};

// --- 정적(static) 멤버 변수 초기화 ---
const std::vector<std::vector<std::vector<std::string>>> Blocks::allShapes = {
    // Type 0: I 블록 (하늘색)
    {
        {   ".I..", 
            ".I..", 
            ".I..", 
            ".I.."}, // 회전 0
        
        {   "....", 
            "....", 
            "IIII", 
            "...."}, // 회전 1
        
        {   "..I.", 
            "..I.", 
            "..I.", 
            "..I."}, // 회전 2
        
        {   "....", 
            "....", 
            "IIII", 
            "...."}  // 회전 3 (회전 1과 동일)
    },

    // Type 1: O 블록 (노란색)
    {
        {   "....",
            ".OO.", 
            ".OO.", 
            "...."}, // 모든 회전 상태가 동일

        {   "....", 
            ".OO.", 
            ".OO.",
            "...."},

        {   "....",
            ".OO.",
            ".OO.",
            "...."},
        
        {   "....",
            ".OO.",
            ".OO.",
            "...."}
    },

    // Type 2: T 블록 (보라색)
    {
        {   "....", 
            ".T..", 
            "TTT.", 
            "...."}, // 회전 0

        {   ".T..", 
            "TT..", 
            ".T..", 
            "...."}, // 회전 1

        {   "....", 
            "....", 
            "TTT.", 
            ".T.."}, // 회전 2

        {   ".T..", 
            ".TT.", 
            ".T..", 
            "...."}  // 회전 3
    },

    // Type 3: L 블록 (주황색)
    {
        {   "....", 
            "..L.", 
            "LLL.", 
            "...."}, // 회전 0

        {   ".LL.", 
            "..L.", 
            "..L.", 
            "...."}, // 회전 1

        {   "....", 
            "LLL.", 
            "L...", 
            "....",}, // 회전 2

        {   ".L..", 
            ".L..",
            ".LL.", 
            "...."}  // 회전 3
    },

    // Type 4: J 블록 (파란색)
    {
        {   "....", 
            "J...", 
            "JJJ.", 
            "...."}, // 회전 0

        {   "..J.",
            "..J.",
            ".JJ.",
            "...."}, // 회전 1

        {   "....", 
            "JJJ.", 
            "..J.", 
            "...."}, // 회전 2
        
         {  ".JJ.",
            ".J..",
            ".J..",
            "...."}  // 회전 3
    },

    // Type 5: S 블록 (초록색)
    {
        {   "....", 
            ".SS.", 
            "SS..", 
            "...."}, // 회전 0

        {   "S...", 
            "SS..", 
            ".S..", 
            "...."}, // 회전 1

        {   "....", 
            ".SS.", 
            "SS..", 
            "...."}, // 회전 2 (회전 0과 동일)

        {   "S...",
            "SS..", 
            ".S..", 
            "...."}  // 회전 3 (회전 1과 동일)
    },

    // Type 6: Z 블록 (빨간색)
    {
        {   "....", 
            "ZZ..", 
            ".ZZ.", 
            "...."}, // 회전 0

        {   "..Z.", 
            ".ZZ.", 
            ".Z..", 
            "...."}, // 회전 1

        {   "....", 
            "ZZ..", 
            ".ZZ.", 
            "...."}, // 회전 2 (회전 0과 동일)

        {   "..Z.", 
            ".ZZ.", 
            ".Z..", 
            "...."}  // 회전 3 (회전 1과 동일)
    }
};

// --- 멤버 함수 정의 ---

Blocks::Blocks(int type, int rotation)
{
    this->type = type;
    this->rotation = rotation;
}

std::vector<std::string> Blocks::getShape()
{
    return allShapes[this->type][this->rotation];
}