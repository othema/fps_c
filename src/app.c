#include "app.h"
#include "assets.h"
#include "fp_controller.h"
#include "map/mapgen.h"
#include "map/render.h"
#include "entity.h"
#include "entities/vehicle.h"

#include <raylib.h>
#include <raymath.h>

#define WINDOW_W 1200
#define WINDOW_H 800
#define FPS 120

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

	fp_controller_init(&a->fpc);

	DisableCursor();

	map = mapgen(3, 32, &a->assets, MODEL_SCALE);

	car.position = (Vector3){ 0, 0, 0 };
	car.size = (Vector3){ 1, 1, 1 };

	entity_vehicle_init(&car, &a->assets, (Vector3){ 0, 0, 0 });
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

	fp_controller_update(&a->fpc);
}

static void app_render(App *a) {
	BeginDrawing();

	ClearBackground(WHITE);


	BeginMode3D(a->fpc.cam);

	// map_render((Vector3){ 0, 0, 0}, map, &a->assets);

	DrawGrid(20, 1);

	entity_render(&car, a);

	EndMode3D();

	entity_render_2d(&car, a);

	DrawFPS(10, 10);
	DrawText(
		TextFormat("x,y,z: (%.1f, %.1f, %.1f)", a->fpc.cam.position.x, a->fpc.cam.position.y, a->fpc.cam.position.z),
		10, 31, 20, BLACK
	);

	EndDrawing();
}
