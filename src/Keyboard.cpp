#include "MHope/Keyboard.h"
#include <conio.h>

namespace hope
{
bool isKeyPressed(char key)
{
    if (_kbhit())
    {
        char gettedKey = _getch();
        return gettedKey == key;
    }
    return false;
}
}