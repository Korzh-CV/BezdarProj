#pragma once

#include <vector>

class Keyboard
{
public:
    Keyboard(const Keyboard&) = delete;
    Keyboard& operator=(const Keyboard&) = delete;

    static Keyboard& GetInstance();



    bool IsKeyPressed(unsigned char keycode) const;


    void OnKeyPressed(unsigned char keycode);
    void OnKeyReleased(unsigned char keycode);
    void SetTargetX(float x) { targetX = x; }
	float GetTargetX() const { return targetX; }
	void SetTargetFlag(bool flag) { TargetFlag = flag; }
	bool GetTargetFlag() const { return TargetFlag; }

private:
    Keyboard(); 

    static constexpr unsigned int nKeys = 256;
    std::vector<bool> keyStates;

    float targetX = 0.0f;

	bool TargetFlag = false;

};