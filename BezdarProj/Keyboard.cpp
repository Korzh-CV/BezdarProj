#include "Keyboard.h"

Keyboard::Keyboard()
    : keyStates(nKeys, false) 
{
}

Keyboard& Keyboard::GetInstance()
{
    static Keyboard instance; 
    return instance;
}

bool Keyboard::IsKeyPressed(unsigned char keycode) const
{
    if (keycode >= nKeys) {
        return false;
    }
    return keyStates[keycode];
}

void Keyboard::OnKeyPressed(unsigned char keycode)
{
    if (keycode < nKeys) {
        keyStates[keycode] = true;
    }
}

void Keyboard::OnKeyReleased(unsigned char keycode)
{
    if (keycode < nKeys) {
        keyStates[keycode] = false;
    }
}