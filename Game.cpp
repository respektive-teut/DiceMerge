//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Game.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFormGame *FormGame;
//---------------------------------------------------------------------------
__fastcall TFormGame::TFormGame(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TFormGame::FormCreate(TObject *Sender)
{
	field = new GameField(); // створюємо ігрове поле
	manager = new GameManager(field); // створюємо менеджер гри

	// встановлюємо розміри PaintBox1
	PaintBox1->Width = field->GetWidth() * CELL_SIZE;
	PaintBox1->Height = field->GetHeight() * CELL_SIZE;

	LabelScore->Caption = "Очки: 0";
	DrawCubeOnPaintBox2(manager->GetNextCubeLevel()); // Малюємо наступний кубик
}
//---------------------------------------------------------------------------
void __fastcall TFormGame::PaintBox1Paint(TObject *Sender)
{
	DrawField();
}
//---------------------------------------------------------------------------

void TFormGame::DrawField()
{
	const int CELL_SIZE = 60;  // розмір клітинки
	TCanvas *canvas = PaintBox1->Canvas;

	// очищаємо все поле білим
	canvas->Brush->Color = clWhite;
	canvas->FillRect(PaintBox1->ClientRect);

	const int margin = 5; // відступи всередині клітинок

	// шрифт цифр
    canvas->Font->Size = 16;
	canvas->Font->Style = TFontStyles() << fsBold;
	canvas->Font->Color = clBlack;

	// проходимо по всіх клітинках
	for (int x = 0; x < field->GetWidth(); ++x)
	{
        for (int y = 0; y < field->GetHeight(); ++y)
		{
			int px = x * CELL_SIZE;  // позиція клітинки по X
			int py = y * CELL_SIZE;  // позиція клітинки по Y

			// контур клітинки
			canvas->Pen->Color = clBlack;
            canvas->Brush->Style = bsClear;
            canvas->Rectangle(px, py, px + CELL_SIZE, py + CELL_SIZE);

			Cube* cube = field->GetCube(x, y);  // отримуємо кубик в цій клітинці
			if (cube)
			{
				int level = cube->GetLevel(); // рівень кубика

				// вибираємо колір кубика
				TColor cubeColor;
				switch (level)
				{
					case 1: cubeColor = clSkyBlue; break;
					case 2: cubeColor = clLime; break;
					case 3: cubeColor = clYellow; break;
					case 4: cubeColor = clFuchsia; break;
					case 5: cubeColor = clAqua; break;
					case 6: cubeColor = clRed; break;
					default: cubeColor = clGray; break;
				}

				// кубик з відступом
				TRect rect = Rect(px + margin, py + margin, px + CELL_SIZE - margin, py + CELL_SIZE - margin);
				canvas->Brush->Color = cubeColor;
				canvas->Brush->Style = bsSolid;
				canvas->FillRect(rect);

				// номер кубика
				AnsiString text = IntToStr(level);
				int textWidth = canvas->TextWidth(text);
				int textHeight = canvas->TextHeight(text);
				int textX = px + (CELL_SIZE - textWidth) / 2;
				int textY = py + (CELL_SIZE - textHeight) / 2;
				canvas->TextOut(textX, textY, text);
			}
		}
	}
}

void __fastcall TFormGame::PaintBox1MouseDown(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, int X, int Y)
{
	int cx = X / CELL_SIZE; // визначаємо клітинку по X
	int cy = Y / CELL_SIZE; // визначаємо клітинку по Y

	// розмістити кубик на це місце
	if (manager->PlaceCurrentCube(cx, cy))
	{
		int earned = manager->CheckAndMerge(); // перевірка і об'єднання кубиків
		LabelScore->Caption = "Рахунок: " + IntToStr(manager->GetScore());
		PaintBox1->Repaint(); // перемальовує ігрове поле
		DrawCubeOnPaintBox2(manager->GetNextCubeLevel());

		// якщо немає вільних клітинок гра закінчена
		if (!manager->HasFreeCells())
		{
			ShowMessage("Гра закінчена! Рахунок: " + IntToStr(manager->GetScore()));
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TFormGame::ButtonExitClick(TObject *Sender)
{

	ShowMessage("Рахунок: " + IntToStr(manager->GetScore()));
	Close();

}
//---------------------------------------------------------------------------

void __fastcall TFormGame::DrawCubeOnPaintBox2(int level)
{
	TCanvas *canvas = PaintBox2->Canvas;
	canvas->Brush->Color = clWhite; // Заповнюємо білим кольором
	canvas->FillRect(PaintBox2->ClientRect);

	TColor cubeColor;
	switch (level)
	{
		case 1: cubeColor = clSkyBlue; break;
		case 2: cubeColor = clLime; break;
		case 3: cubeColor = clYellow; break;
		case 4: cubeColor = clFuchsia; break;
		case 5: cubeColor = clAqua; break;
		case 6: cubeColor = clRed; break;
		default: cubeColor = clGray; break;
	}

	// кубик PaintBox2
	TRect rect = Rect(20, 20, PaintBox2->Width - 20, PaintBox2->Height - 20);
	canvas->Brush->Color = cubeColor;
	canvas->FillRect(rect);

	// номінал кубика
	canvas->Font->Color = clBlack;
	canvas->Font->Size = 24;
	canvas->Font->Style = TFontStyles() << fsBold;

	AnsiString text = IntToStr(level);
	int textWidth = canvas->TextWidth(text);
	int textHeight = canvas->TextHeight(text);
	int centerX = (PaintBox2->Width - textWidth) / 2;
	int centerY = (PaintBox2->Height - textHeight) / 2;

	canvas->TextOut(centerX, centerY, text);

}


void __fastcall TFormGame::ButtonResetClick(TObject *Sender)
{
	manager -> ResetGame();  // скидаємо гру в менеджері
	DrawField();
	LabelScore->Caption = "Очки: 0";
}
//---------------------------------------------------------------------------

