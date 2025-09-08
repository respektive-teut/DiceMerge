//---------------------------------------------------------------------------

#ifndef GameFieldH
#define GameFieldH
//---------------------------------------------------------------------------
#include "Cube.h"

class GameField
{
private:
	static const int WIDTH = 5;  // Ширина поля
	static const int HEIGHT = 5; // Висота поля

	Cube* field[WIDTH][HEIGHT]; // nullptr якщо клітинка порожня

public:
    GameField();
    ~GameField();

    Cube* GetCube(int x, int y) const;
	bool IsEmpty(int x, int y) const; // перевірка чи порожня клітинка
	bool PlaceCube(int x, int y, Cube* cube); // розмістити кубик у клітинці
	void RemoveCube(int x, int y);  // видалення кубика
	void ClearField();  // Очищення поля

    int GetWidth() const { return WIDTH; }
	int GetHeight() const { return HEIGHT; }

	Cube* (*GetField())[5];   // доступ до внутрішнього масиву кубиків
};


#endif
