//---------------------------------------------------------------------------

#ifndef CubeH
#define CubeH
//---------------------------------------------------------------------------

class Cube
{
private:
	int level; // номінал кубиків (1-7)

public:
	Cube(int lvl); //конструктор який приймає номінал кубика
	int GetLevel() const;
	void SetLevel(int lvl);

	bool IsBomb() const; // кубик level 7
};

#endif
