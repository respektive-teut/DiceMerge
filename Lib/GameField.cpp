//---------------------------------------------------------------------------

#pragma hdrstop

#include "GameField.h"
#include <iostream>
//---------------------------------------------------------------------------
#pragma package(smart_init)

GameField::GameField()
{
	// Ініціалізація ігрового поля
    for (int x = 0; x < WIDTH; ++x)
        for (int y = 0; y < HEIGHT; ++y)
			field[x][y] = NULL;
}

GameField::~GameField()
{
	// очищує поле від кубиків при знищенні об'єкта
    ClearField();
}

Cube* GameField::GetCube(int x, int y) const
{
	// повертає вказівник на кубик у клітинці якщо координати в межах поля
	if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
        return field[x][y];
	return NULL;   // якщо координати виходять за межі повертає NULL
}

bool GameField::IsEmpty(int x, int y) const
{
	return GetCube(x, y) == NULL;
}

bool GameField::PlaceCube(int x, int y, Cube* cube)
{
    if (IsEmpty(x, y))
    {
        field[x][y] = cube;
        return true;
    }
	return false;
}

void GameField::RemoveCube(int x, int y)
{
    if (!IsEmpty(x, y))
	{
        delete field[x][y];
        field[x][y] = NULL;
	}
}

void GameField::ClearField()
{
	for (int x = 0; x < WIDTH; ++x)
		for (int y = 0; y < HEIGHT; ++y)
			RemoveCube(x, y);
}

Cube* (*GameField::GetField())[5] // метод доступу к полю
{
	return field;
}
