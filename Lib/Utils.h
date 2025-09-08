//---------------------------------------------------------------------------

#ifndef UtilsH
#define UtilsH
//---------------------------------------------------------------------------

#include "Cube.h"

namespace MyGame
{
    struct Point
    {
        int x;
        int y;
    };

    class Utils
    {
    public:
        static const int MAX_GROUP_SIZE = 25;

		// повертає кількість сусідів (4 направления)
        static int GetNeighbors(int x, int y, int width, int height, Point outNeighbors[4]);

		// Пошук пов’язаних кубиків
		static int FindConnectedCubes(int x, int y, int level, Cube* field[5][5], Point outGroup[25], bool visited[5][5]);
    };
}

#endif
