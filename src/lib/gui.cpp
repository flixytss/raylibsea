#include "general.hpp"
#include <filesystem>
#include <raylib.h>
#include <gui.hpp>
#include <string>

// --- UINODE::Childrens ---
const UINode::Childrens UINode::get_childrens() { return UINode::Childrens(&this->childrens_group, this); }
void UINode::Childrens::erase(int index) const { this->childrens->erase(this->childrens->begin() + index); }
UINode* UINode::Childrens::at(int index) const { return this->childrens->at(index); }
int UINode::Childrens::size() const { return this->childrens->size(); }
void UINode::Childrens::append(UINode* node) const {
    if ( node->id ) node->father->get_childrens().erase(node->id - 1);
    node->father = this->dad;
    node->id = this->childrens->size() + 1;
    
    this->childrens->push_back(node);
}

// --- UINODE ---
const Vector2 UINode::get_pos() { return this->pos; }
const Vector2 UINode::get_siz() { return this->siz; }
void UINode::erase_itself() { if (this->father) this->father->get_childrens().erase(this->id - 1); }
const UINode* UINode::get_father() { return this->father; }
const Rectangle UINode::to_rectangle() { return { this->pos.x, this->pos.y, this->siz.x, this->siz.y }; }
const bool UINode::is_visible() { return this->visible; }
void UINode::set_visibility(bool b) { this->visible = b; }
void UINode::enable_follow_parent() { this->sticky = true; }
void UINode::stayin_parent_pos() { this->move(this->father->pos.x + this->horizontal_plus, this->father->pos.y + this->vertical_plus); }
void UINode::move(float x, float y) { this->pos = { x, y }; }
void UINode::change_offset(float x, float y) {
    this->horizontal_plus = x;
    this->vertical_plus = y;
}
void UINode::followf() { if (this->sticky && this->father) this->stayin_parent_pos(); }

// --- UIBUTTON ---
UIButton::UIButton(Vector2 position, Vector2 size, void(*onclick)(InData), UIScene* scene) {
    this->pos = position; this->siz = size; this->type = ClassButton;
    this->click = onclick;
    this->scene = scene;
}
UIButton::UIButton(float x, float y, float sx, float sy, void(*onclick)(InData), UIScene* scene) {
    this->pos = { x, y }; this->siz = { sx, sy }; this->type = ClassButton;
    this->click = onclick;
    this->scene = scene;
}
void UIButton::keep_calling() { this->heep = true; }
const bool UIButton::is_clicking() { return this->clicking; }
const bool UIButton::is_hovering() { return this->hovering; }
void UIButton::set(void(*onclick)(InData)) { this->click = onclick; }
void UIButton::set(UIScene* scene) { this->scene = scene; }
void UIButton::draw() {
    if (this->father) if (!this->father->is_visible()) return;
    if (this->visible) DrawRectangleLines(this->pos.x, this->pos.y, this->siz.x, this->siz.y, this->basecolor);
}
void UIButton::update() {
    this->followf();
    for ( const UINode* node : this->childrens_group ) { ((UIButton*)node)->update(); }

    this->draw();
    if ( CheckCollisionRecs(this->to_rectangle(), { this->scene->get_mousepos().x, this->scene->get_mousepos().y, 5, 5 }) && this->enabled ) {
        this->hovering = true;
        SetMouseCursor(this->mouse_cursor);
        if (this->heep) {
            if ( IsMouseButtonDown(MOUSE_LEFT_BUTTON) ) this->click({ this, LeftClick, this->scene });
            else if ( IsMouseButtonDown(MOUSE_RIGHT_BUTTON) ) this->click({ this, RigthClick, this->scene });
            else if ( IsMouseButtonDown(MOUSE_MIDDLE_BUTTON) ) this->click({ this, MiddleClick, this->scene });
        } else {
            if ( IsMouseButtonPressed(MOUSE_LEFT_BUTTON) ) this->click({ this, LeftClick, this->scene });
            else if ( IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) ) this->click({ this, RigthClick, this->scene });
            else if ( IsMouseButtonPressed(MOUSE_MIDDLE_BUTTON) ) this->click({ this, MiddleClick, this->scene });
        }
        if ( IsMouseButtonDown(MOUSE_LEFT_BUTTON) ) this->clicking = true;
        else if ( IsMouseButtonDown(MOUSE_RIGHT_BUTTON) ) this->clicking = true;
        else if ( IsMouseButtonDown(MOUSE_MIDDLE_BUTTON) ) this->clicking = true;
        else this->clicking = false;
    } else
        this->hovering = false;
}
void UIButton::disabled(bool b) { this->enabled = b; }
void UIButton::set_base_color(const Color color) { this->basecolor = color; }
void UIButton::add_label(UILabel* l, Vector2 offset) {
    l->enable_follow_parent();
    l->change_offset(offset.x, offset.y);

    this->get_childrens().append(l);
}

UIImage::UIImage(Vector2 position, const std::string pathtoimage) {
    this->type = ClassImage;
    this->pos = position;
    if ( !std::filesystem::exists(pathtoimage) ) { if (this->fallback) this->fallback(); return; }

    this->texture = new Texture;
    (*this->texture) = LoadTexture(pathtoimage.c_str());
}
UIImage::~UIImage() { if (this->texture) delete this->texture; }
void UIImage::set(void (*Fallback)()) { this->fallback = Fallback; }
void UIImage::set(Color tint) { this->texturetint = tint; }
void UIImage::resize(Vector2 size) {
    Image i = LoadImageFromTexture(*this->texture);
    ImageResize(&i, size.x, size.y);
    (*this->texture) = LoadTextureFromImage(i);
}
void UIImage::draw() {
    if (this->father) if (!this->father->is_visible()) return;
    if (this->texture && this->visible) DrawTexture(*this->texture, this->pos.x, this->pos.y, this->texturetint);
}
void UIImage::update() { this->followf(); this->draw(); }

UILabel::UILabel(Vector2 _pos, const std::string str, int fontsize) : label(str), size(fontsize) { this->pos = _pos; this->type = ClassLabel; }
void UILabel::set(const std::string str) { this->label = str; };
void UILabel::set_color(const Color color) { this->color = color; }
void UILabel::set_font(const std::string str) { this->font = LoadFont(str.c_str()); }
void UILabel::set_spacing(float spacing) { this->spacing = spacing; }
void UILabel::set_origin(Vector2 origin) { this->origin = origin; }
void UILabel::rotate(float rotation) { this->rotation = rotation; }
void UILabel::draw() {
    if (this->father) if (!this->father->is_visible()) return;
    if (this->visible) DrawTextPro(this->font, this->label.c_str(), this->pos, this->origin, this->rotation, this->size, this->spacing, this->color);
}
void UILabel::update() { this->followf(); this->draw(); }
const std::string UILabel::get_text() { return this->label; }
const Color UILabel::get_color() { return this->color; }
const Font UILabel::get_font() { return this->font; }
const float UILabel::get_spacing() { return this->spacing; }
const Vector2 UILabel::get_origin() { return this->origin; }
const float UILabel::get_font_size() { return this->size; }