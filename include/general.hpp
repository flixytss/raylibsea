#pragma once

#include <raylib.h>
#include <vector>

typedef enum ClicksMode {
    LeftClick = 0,
    RigthClick = 1,
    MiddleClick = 2
} ClicksMode;

class UINode;
class UIButton;

class UIScene {
    Vector2 cursorpos { 0 };

    public:
        std::vector<UINode*> childrens;

        void update();
        const Vector2 get_mousepos();
        void append(UINode* node);
        void clear();
};