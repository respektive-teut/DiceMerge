//---------------------------------------------------------------------------

#ifndef GameH
#define GameH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>

#include "GameManager.h"
#include "GameField.h"
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFormGame : public TForm
{
__published:	// IDE-managed Components
	TPaintBox *PaintBox1;
	TLabel *LabelScore;
	TButton *ButtonExit;
	TPaintBox *PaintBox2;
	TButton *ButtonReset;

	void __fastcall FormCreate(TObject *Sender);
	void __fastcall PaintBox1Paint(TObject *Sender);

	// обробник події кліку мишкою на PaintBox1
	void __fastcall PaintBox1MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y);

	void __fastcall ButtonExitClick(TObject *Sender);
	void __fastcall ButtonResetClick(TObject *Sender);

private:
	GameField* field;
	GameManager* manager;

	static const int CELL_SIZE = 60;

	void DrawField();   // функція яка малює все ігрове поле

public:		// User declarations
	__fastcall TFormGame(TComponent* Owner);
	void __fastcall DrawCubeOnPaintBox2(int level); // функція малювання кубика у PaintBox2
};
//---------------------------------------------------------------------------
extern PACKAGE TFormGame *FormGame;
//---------------------------------------------------------------------------
#endif
