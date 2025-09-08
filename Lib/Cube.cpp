//---------------------------------------------------------------------------

#pragma hdrstop

#include "Cube.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

Cube::Cube(int lvl)
{
    level = lvl;
}

int Cube::GetLevel() const
{
    return level;
}

void Cube::SetLevel(int lvl)
{
    level = lvl;
}

bool Cube::IsBomb() const
{
    return level == 7;
}
