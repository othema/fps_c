#include "app.h"
#include "assets.h"
#include "map/mapgen.h"
#include "map/render.h"
#include "entity.h"

#include "entities/player.h"
#include "entities/vehicle.h"

#include <raylib.h>
#include <raymath.h>

#define MODEL_SCALE 1.0f

static void app_update(App *a);
static void app_render(App *a);

Map *map;  // TODO: Move to global App struct

Entity car;

void app_init(App *a) {
	SetTraceLogLevel(LOG_ERROR);

	InitWindow(WINDOW_W, WINDOW_H, "app");
	SetTargetFPS(FPS);

	// Load assets
	assets_load(&a->assets);

	// Camera init
	a->cam.position = (Vector3){ 0.0f, 4.0f, 4.0f };
	a->cam.target = (Vector3){ 0.0f, 0.0f, 0.0f };
	a->cam.up = (Vector3){ 0.0f, 1.0f, 0.0f };
	a->cam.fovy = CAM_FOV;
	a->cam.projection = CAMERA_PERSPECTIVE;
	UpdateCamera(&a->cam, CAMERA_CUSTOM);

	// Initiate player
	entity_player_init(&a->player, (Vector3){ 0, 0, 0 });
	a->cam_owner = &a->player;

	entity_vehicle_init(&car, &a->assets, (Vector3){ 0, 0, 0 });

	DisableCursor();

	map = mapgen(3, 32, &a->assets, MODEL_SCALE);

}

void app_run(App *a) {
	while (!WindowShouldClose()) {
		app_update(a);
		app_render(a);
	}
}

void app_quit(App *a) {
	entity_free_data(&car);

	map_free(map);
	assets_free(&a->assets);

	CloseWindow();
}

// In-app functions

static void app_update(App *a) {
	entity_update(&car, a);

	if (a->cam_owner == &a->player)
		entity_update(&a->player, a);
}

static void app_render(App *a) {
	BeginDrawing();

	ClearBackground(WHITE);


	BeginMode3D(a->cam);

	// map_render((Vector3){ 0, 0, 0}, map, &a->assets);

	DrawGrid(20, 1);

	entity_render(&car, a);

	EndMode3D();

	entity_render_2d(&car, a);

	DrawFPS(10, 10);
	DrawText(
		TextFormat("x,y,z: (%.1f, %.1f, %.1f)", a->cam.position.x, a->cam.position.y, a->cam.position.z),
		10, 31, 20, BLACK
	);

	EndDrawing();
}
