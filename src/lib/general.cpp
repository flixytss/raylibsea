#include <general.hpp>
#include <gui.hpp>
#include <raylib.h>

const UIClasses get_type(UINode* node) { return ((UIButton*)node)->type; }

void UIScene::update() {
    this->cursorpos = GetMousePosition();

    bool usingcursor = false;
    for (UINode* node : this->childrens) {
        ((UIButton*)node)->update();
        if ( get_type(node) == ClassButton ) { if ( ((UIButton*)node)->is_hovering() ) usingcursor = true; }
        if ( !usingcursor ) SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }
}
const Vector2 UIScene::get_mousepos() { return this->cursorpos; }
void UIScene::append(UINode* node) { this->childrens.push_back(node); }
void UIScene::clear() { this->childrens.clear(); }