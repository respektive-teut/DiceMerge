//---------------------------------------------------------------------------

#ifndef GameManagerH
#define GameManagerH
//---------------------------------------------------------------------------
#include "GameField.h"

class GameManager
{
private:
	GameField* field;
	int score;
	int currentCubeLevel; // доступний рівень кубиків

	bool IsLevelUnlocked(int level) const; // перевірка максимального рівня на полі

public:
	GameManager(GameField* gameField);
	~GameManager();

	int GetScore() const;

	int nextCubeLevel; // рівень наступного кубика

	int GetCurrentCubeLevel() const;
	void SetCurrentCubeLevel(int level); // встановлюємо поточний рівень кубику

	bool PlaceCurrentCube(int x, int y); //  поставити кубик
	int CheckAndMerge(); // перевірка та об'єднання кубиків

	bool HasFreeCells() const; // перевірка чи є порожня клітинка
	void UpdateCurrentCubeLevel();   // оновлює доступний рівень кубиків

	int GetNextCubeLevel() const;  // повернетає рівень наступного кубика
	void GenerateNextCubeLevel();  // генерує рівень наступного кубика

	void ResetGame();
};

#endif
