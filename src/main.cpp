#include "general.hpp"
#include "gui.hpp"
#include <raylib.h>

int main(int argc, char** argv) {
	InitWindow(800, 600, "Debug");
	SetTargetFPS(60);

	// Library
	UIScene scene;

	UIImage image ({400, 400}, "img/unnamed.png");
	// image.set({ 100, 20, 40, 255 });
	scene.append(&image);
	// image.resize({100, 100});

	UILabel label({100, 400}, "Label 1", 24);
	label.set_spacing(2);
	label.set_color({100, 20, 40, 255});

	UIButton button {{ 100, 100 }, { 100, 80 }, [](UIButton::InData data){
		data.me->set_visibility(!data.me->is_visible());
	}, &scene};
	UIButton button_child {{ 100, 200 }, { 100, 80 }, [](UIButton::InData data){
		//data.me->enable_follow_parent();
		//data.me->set_base_color({255, 0, 0, 255});
		//data.me->change_offset(-50, 0);

		data.scene->clear();
	}, &scene};
	
	button.get_childrens().append(&button_child);
	button.add_label(&label, { 20, 20 });

	scene.append(&button);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);

		scene.update();

		DrawText(TextFormat("%f, %f\nButton hover: %s\nButton childrens: %d\nLabel x: %f, y: %f", scene.get_mousepos().x, scene.get_mousepos().y, button.is_hovering() ? "true" : "false", button.get_childrens().size(), label.get_pos().x, label.get_pos().y), 0, 0, 16, BLACK);

		EndDrawing();
	}

	CloseWindow();

	return 0;
}