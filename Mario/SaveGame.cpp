#include "SaveGame.h"
#include <fstream>

bool completed[7] = { false };

void LoadSave()
{
    std::ifstream f("save.txt");

    // nếu chưa có file save
    if (!f.is_open())
    {
        completed[1] = false;
        completed[2] = false;
        completed[3] = false;
        completed[4] = false;
        completed[5] = false;
        completed[6] = false;
        return;
    }

    for (int i = 1; i <= 6; i++)
        f >> completed[i];

    f.close();
}

void SaveGame()
{
    std::ofstream f("save.txt");

    for (int i = 1; i <= 6; i++)
        f << completed[i] << " ";

    f.close();
}