#include <iostream>
#include <conio.h>      // _kbhit(), _getch()를 사용하기 위한 헤더 (Windows 전용)
#include <windows.h>    // Sleep(), 콘솔 제어 함수를 사용하기 위한 헤더 (Windows 전용)
#include <vector>
#include <string>

// --- 게임 설정 ---
const int BOARD_WIDTH = 12;  // 보드 가로 크기 (테두리 포함)
const int BOARD_HEIGHT = 22; // 보드 세로 크기 (테두리 포함)

const int NEXT_PIECE_BOX_SIZE = 4; // 다음 블록 표시 영역 크기 

// --- 블록의 현재 위치 좌표 ---
// 왼쪽 위 꼭짓점을 기준으로 함
int blockX = 1;
int blockY = 1;

// 커서를 숨기는 함수
void hideCursor()
{
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// 화면을 그리는 함수
void draw()
{
    // 1. 화면 지우기
    system("cls");

    // 2. 게임 보드 데이터 생성 (2차원 char 벡터)
    std::vector<std::string> board(BOARD_HEIGHT + 10, std::string(BOARD_WIDTH + 10, ' '));

    // 3. 보드에 테두리 그리기
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (y == 0 || y == BOARD_HEIGHT - 1) {
                board[y][x] = '-';
			}
            if (x == 0 || x == BOARD_WIDTH - 1) {
                board[y][x] = '|';
            }
        }
    }

	// 다음 블록 표시 영역 그리기
	board[0].replace(BOARD_WIDTH + 2, NEXT_PIECE_BOX_SIZE, "-Next-");
    for (int y = 1; y < NEXT_PIECE_BOX_SIZE + 3; ++y) {
        for (int x = BOARD_WIDTH + 1; x < BOARD_WIDTH + NEXT_PIECE_BOX_SIZE + 3; ++x) {
            if (y == 1 || y == NEXT_PIECE_BOX_SIZE + 2) {
                board[y][x] = '-';
            }
            if (x == BOARD_WIDTH + 1 || x == BOARD_WIDTH + NEXT_PIECE_BOX_SIZE + 2) {
                board[y][x] = '|';
            }
        }
	}

    // 4. 현재 좌표에 블록 그리기
    // 블록이 보드 밖으로 나가지 않도록 경계 확인
    if (blockY >= 0 && blockY < BOARD_HEIGHT && blockX >= 0 && blockX + 3 < BOARD_WIDTH) {
        board[blockY].replace(blockX, 4, "####");
    }

    // 5. 생성된 보드 데이터를 콘솔에 한 번에 출력
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        std::cout << board[y] << std::endl;
    }

    // 디버깅용 좌표 출력
    std::cout << "\nBlock Position: (" << blockX << ", " << blockY << ")" << std::endl;
}

// 사용자 입력을 처리하는 함수
void handleInput()
{
    if (_kbhit()) { // 키보드 입력이 있었는지 확인
        int key = _getch(); // 어떤 키가 눌렸는지 가져옴 (버퍼를 비움)

        // 화살표 키는 2개의 코드(224, 실제 키 값)로 입력됨
        if (key == 224) {
            key = _getch(); // 실제 방향 키 값을 얻어옴
            switch (key) {
   //         // 회전은 z
			//case 122: // 'z' 키
   //             if (blockX > 1) blockX--;
   //             break;
            case 75: // 왼쪽 화살표
                if (blockX > 1) blockX--;
                break;
            case 77: // 오른쪽 화살표
                if (blockX < BOARD_WIDTH - 5) blockX++; // 블록 길이(4)와 테두리(1) 고려
                break;
            case 72: // 위쪽 화살표
                if (blockY > 0) blockY--;
                break;
            case 80: // 아래쪽 화살표
                if (blockY < BOARD_HEIGHT - 2) blockY++;
                break;
            }
        }
    }
}


int main()
{
    hideCursor(); // 실행 시 깜빡이는 커서 숨기기

    // 게임 루프
    while (true) {
        draw();         // 현재 상태를 화면에 그림
        handleInput();  // 사용자 입력을 확인하고 좌표를 업데이트
        Sleep(50);      // 0.05초 대기
    }
}