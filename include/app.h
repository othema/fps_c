#pragma once

#include "entity.h"
#include "assets.h"

#include <raylib.h>

#define WINDOW_W 1200
#define WINDOW_H 800
#define FPS 120
#define CAM_FOV 80

typedef struct App {
	Assets assets;

	Entity player;

	Camera3D cam;

	// Who has permission to control the camera in the game?
	Entity *cam_owner;
} App;

void app_init(App *a);
void app_run(App *a);
void app_quit(App *a);