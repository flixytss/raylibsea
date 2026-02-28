#pragma once

#include <cstddef>
#include <general.hpp>
#include <raylib.h>
#include <string>
#include <vector>

typedef enum UIClasses {
    ClassNode = 0,
    ClassButton = 1,
    ClassImage = 2,
    ClassLabel = 3
} UIClasses;
typedef enum MouseCursors {
    CursorArrow = MOUSE_CURSOR_ARROW,
    CursorIBeam = MOUSE_CURSOR_IBEAM
} MouseCursors;

class UINode {
    protected:
        Vector2 pos { 0 };
        Vector2 siz { 0 };
        UIClasses type = ClassNode;

        std::vector<UINode*> childrens_group;
        UINode* father = nullptr;
        size_t id = 0;

        UIScene* scene = nullptr;
        
        bool visible = true;

        float horizontal_plus = 0.f;
        float vertical_plus = 0.f;
        bool sticky = false;
        void followf();

        friend const UIClasses get_type(UINode* node);
    public:
        class Childrens {
            std::vector<UINode*>* childrens = nullptr;
            UINode* dad;
            public:
                Childrens(std::vector<UINode*>* ptr, UINode* dadptr) : childrens(ptr), dad(dadptr) {}

                void append(UINode* node) const;
                void erase(int index) const;
                UINode* at(int index) const;
                int size() const;
        };

        virtual const Vector2 get_pos();
        virtual const Vector2 get_siz();
        virtual const Childrens get_childrens();
        virtual const UINode* get_father();
        virtual const Rectangle to_rectangle();
        virtual const bool is_visible();

        virtual void draw() = 0;
        virtual void update() = 0;
        virtual void erase_itself();
        virtual void set_visibility(bool);
        virtual void enable_follow_parent();
        virtual void stayin_parent_pos();
        virtual void move(float x, float y);
        virtual void change_offset(float x, float y);
};
class UIImage : public UINode {
    void (*fallback)() = nullptr;

    Texture* texture = nullptr;
    Color texturetint { 255, 255, 255, 255 };

    public:
        UIImage(Vector2 position, const std::string pathtoimage);
        ~UIImage();

        void set(void (*Fallback)());
        void set(Color tint);
        void resize(Vector2 size);

        void draw() override;
        void update() override;
};
class UILabel : public UINode {
    std::string label;
    Color color { 0, 0, 0, 255 };
    Font font = GetFontDefault();
    float size = 16;
    float rotation = 0;
    float spacing = 0;
    Vector2 origin { 0, 0 };

    public:
        UILabel(Vector2 pos, const std::string str, int fontsize);

        const std::string get_text();
        const Color get_color();
        const Font get_font();
        const float get_spacing();
        const Vector2 get_origin();
        const float get_font_size();

        void set(const std::string str);
        void set_color(const Color color);
        void set_font(const std::string str);
        void set_spacing(float spacing);
        void set_origin(Vector2 origin);
        void rotate(float rotation);

        void draw() override;
        void update() override;
};
class UIButton : public UINode {
    bool clicking = false;
    bool hovering = false;
    bool heep = false;
    bool enabled = true;

    Color basecolor { 0, 0, 0, 255 };
    int mouse_cursor = CursorArrow;

    public:
        typedef struct InData {
            UIButton* me;
            ClicksMode mode;
            UIScene* scene;
        } InData;
        void (*click)(InData) = nullptr;

        UIButton(Vector2 position, Vector2 size, void(*onclick)(InData), UIScene* scene);
        UIButton(float x, float y, float sx, float sy, void(*onclick)(InData), UIScene* scene);

        const bool is_clicking();
        const bool is_hovering();
        void set(void(*onclick)(InData));
        void set(UIScene* scene);
        void disabled(bool);
        void keep_calling();
        void set_base_color(const Color color);
        void add_label(UILabel* label, Vector2 offset);
        void set_cursor_on_hover(MouseCursors);

        void draw() override;
        void update() override;
};