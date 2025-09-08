//---------------------------------------------------------------------------

#pragma hdrstop

#include "GameManager.h"
#include "Utils.h"
#include "Game.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

using namespace MyGame;

GameManager::GameManager(GameField* gameField)
{
	field = gameField; // запам’ятовуємо вказівник на ігрове поле
	score = 0;
	currentCubeLevel = 1;  // початковий рівень кубика
	GenerateNextCubeLevel();
}

int GameManager::GetScore() const
{
	return score;
}

int GameManager::GetCurrentCubeLevel() const
{
	return currentCubeLevel;
}

void GameManager::SetCurrentCubeLevel(int level)
{
	currentCubeLevel = level;
}

bool GameManager::IsLevelUnlocked(int level) const
{
	// перевірка чи є на полі кубики рівня level
	for (int x = 0; x < 5; ++x)
		for (int y = 0; y < 5; ++y)
		{
			Cube* cube = field->GetCube(x, y);
			if (cube && cube->GetLevel() >= level)
				return true;  // якщо знайшли кубик потрібного рівня, він розблоковано
		}
	return level <= 3; // рівні 1–3 завжди розблокованими
}

bool GameManager::PlaceCurrentCube(int x, int y)
{
	if (!field->IsEmpty(x, y))  // перевірка чи порожня клітинка
		return false;

	Cube* newCube = new Cube(nextCubeLevel);  // Створення кубика наступного рівня
	field->PlaceCube(x, y, newCube);

	GenerateNextCubeLevel(); // Генеруємо наступний кубик для наступного ходу

	return true;
}

int GameManager::CheckAndMerge()
{
	int totalGainedScore = 0;

	bool merged;
	do {
		merged = false;  // чи було у цьому циклі злиття кубиків
		int gainedScore = 0;
		bool visited[5][5] = { false }; // масив відвіданих клітинок
		MyGame::Point group[25]; // масив координат групи кубиків
		Cube* (*cubeField)[5] = field->GetField();

		// проходження по всьому полю
		for (int x = 0; x < 5; ++x)
		{
			for (int y = 0; y < 5; ++y)
			{
				if (!visited[x][y]) // якщо клітинка ще не оброблена
				{
					Cube* cube = cubeField[x][y]; // отримуємо кубик із клітинки
					if (cube)
					{
						int lvl = cube->GetLevel();

						// шукаємо зв’язану групу кубиків того ж рівня
						int count = MyGame::Utils::FindConnectedCubes(x, y, lvl, cubeField, group, visited);

						if (count >= 3)
						{
							merged = true; // відмічаємо що відбулося злиття
							for (int i = 0; i < count; ++i)
                            {
								gainedScore += lvl; // нараховання очків
								field->RemoveCube(group[i].x, group[i].y);
                            }

                            Cube* higherCube = new Cube(lvl + 1);
							field->PlaceCube(group[0].x, group[0].y, higherCube); // ставимо новий кубик у першу клітинку групи

							// якщо новий кубик бомба
							if (higherCube->IsBomb())
							{
								int bx = group[0].x;
								int by = group[0].y;

								// видаляємо 8 сусідніх кубиків
								for (int dx = -1; dx <= 1; ++dx)
								{
									for (int dy = -1; dy <= 1; ++dy)
									{
										int nx = bx + dx;
										int ny = by + dy;

										// перевіряємо що сусід у межах поля
										if (nx >= 0 && nx < 5 && ny >= 0 && ny < 5)
										{
											Cube* neighbor = field->GetCube(nx, ny);
											if (neighbor)
											{
												gainedScore += neighbor->GetLevel(); // нараховуємо очки за сусідів
												field->RemoveCube(nx, ny);
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}

		totalGainedScore += gainedScore;
	} while (merged);  // повторюємо поки відбуваються злиття

	score += totalGainedScore;
	UpdateCurrentCubeLevel(); // оновлюємо доступний рівень кубиків

	return totalGainedScore;
}

bool GameManager::HasFreeCells() const
{
	// перевіряємо чи є порожня клітинка
	for (int x = 0; x < 5; ++x)
		for (int y = 0; y < 5; ++y)
			if (field->IsEmpty(x, y))
				return true;
	return false;
}

void GameManager::UpdateCurrentCubeLevel()
{
	// перевіряємо рівні 4-6
	for (int lvl = 4; lvl <= 6; ++lvl)
	{
		if (!IsLevelUnlocked(lvl)) // якщо рівень не розблокований
		{
			if (currentCubeLevel >= lvl)
				currentCubeLevel = lvl - 1;  // зменшуємо рівень щоб не видавати недоступний
		}
	}
}

void GameManager::ResetGame()
{
	field->ClearField();
	score = 0;
	currentCubeLevel = 1;
}

int GameManager::GetNextCubeLevel() const {
	return nextCubeLevel;
}

void GameManager::GenerateNextCubeLevel() {
	int maxLevel = 3;   // максимальний рівень за замовчуванням
	for (int lvl = 4; lvl <= 6; ++lvl) {
		if (IsLevelUnlocked(lvl)) // якщо рівень розблокований
			maxLevel = lvl; // оновлюємо максимальний доступний рівень
	}
	nextCubeLevel = 1 + rand() % maxLevel;
}

