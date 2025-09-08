//---------------------------------------------------------------------------

#pragma hdrstop

#include "Utils.h"
#include <iostream>
//---------------------------------------------------------------------------
#pragma package(smart_init)

using namespace MyGame;

int Utils::GetNeighbors(int x, int y, int width, int height, MyGame::Point outNeighbors[4])
{
    int count = 0;

    if (x > 0) {
		outNeighbors[count].x = x - 1; // ліва клітинка
        outNeighbors[count].y = y;
        count++;
    }
    if (x < width - 1) {
		outNeighbors[count].x = x + 1; // права клітинка
        outNeighbors[count].y = y;
        count++;
    }
    if (y > 0) {
		outNeighbors[count].x = x;     // верхння клітинка
        outNeighbors[count].y = y - 1;
        count++;
    }
    if (y < height - 1) {
		outNeighbors[count].x = x;     // нижня клытинка
        outNeighbors[count].y = y + 1;
        count++;
    }

    return count;
}

int Utils::FindConnectedCubes(int x, int y, int level, Cube* field[5][5], Point outGroup[25], bool visited[5][5])
{
    int count = 0;

    struct StackItem { int x; int y; };
    StackItem stack[25];
    int stackSize = 0;

	stack[stackSize].x = x;    // додаємо точку в стек
    stack[stackSize].y = y;
    stackSize++;

    visited[x][y] = true;

    while (stackSize > 0)
    {
        stackSize--;
        StackItem current = stack[stackSize];

		outGroup[count].x = current.x;   // додаємо до групи пов’язаних кубиків
        outGroup[count].y = current.y;
        count++;

        Point neighbors[4];
        int nCount = Utils::GetNeighbors(current.x, current.y, 5, 5, neighbors);

        for (int i = 0; i < nCount; ++i)
        {
            int nx = neighbors[i].x;
            int ny = neighbors[i].y;

            if (!visited[nx][ny] && field[nx][ny] != NULL &&
                field[nx][ny]->GetLevel() == level)
            {
				stack[stackSize].x = nx; // додаємо сусіда з таким же рівнем у стек
				stack[stackSize].y = ny;
                stackSize++;

				visited[nx][ny] = true;
			}
		}
    }

    return count;
}
