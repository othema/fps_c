#include "entities/vehicle.h"
#include "assets.h"
#include "entity.h"

#include "app.h"

#include <math.h>
#include <raymath.h>
#include <stdio.h>
#include <raylib.h>

static inline EntityVehicle* get_data(Entity *e);

static void entity_vehicle_update(Entity *e, App *a);
static void entity_vehicle_render(Entity *e, App *a);
static void entity_vehicle_render_2d(Entity *e, App *a);

static void entity_vehicle_enter(Entity *e, App *a);

static const EntityVTable ENTITY_VTABLE_VEHICLE = {
	.entity_update = entity_vehicle_update,
	.entity_render = entity_vehicle_render,
	.entity_render_2d = entity_vehicle_render_2d
};

bool entity_vehicle_init(Entity *e, Assets *a, Vector3 position) {
	// Entity config
	e->position = position;
	e->size = (Vector3){ 1.5f, 1.5f, 3.0f };
	e->type = ENTITY_VEHICLE;
	e->vtable = &ENTITY_VTABLE_VEHICLE;

	// Vehicle-specific
	EntityVehicle *data = entity_malloc_data(e, sizeof(EntityVehicle));
	if (data == NULL) return false;

	data->speed = 1;
	data->model = assets_pick(a, POOL_CAR, 0);

	return true;
}

static void entity_vehicle_update(Entity *e, App *a) {
	e->position.z += get_data(e)->speed * GetFrameTime();

	if (a->cam_owner == e) {
		a->cam.target = e->position;
	}

	// TODO: Implement vehicle follow camera. Here is some example code on how to move relative to a vectors rotation.

	// 	Vector3 move_forward = { sinf(data->yaw), 0.0f, cosf(data->yaw) };
	// Vector3 move_right = Vector3Normalize(Vector3CrossProduct(move_forward, DIR_UP));
	// Vector3 wish_dir = Vector3Add(
	// 	Vector3Scale(move_forward, -inp.y),
	// 	Vector3Scale(move_right, inp.x)
	// );
}

static void entity_vehicle_render(Entity *e, App *a) {
	DrawModel(
		*assets_get_model(&a->assets, get_data(e)->model),
		e->position,
		1.7,
		WHITE
	);
}

static void entity_vehicle_render_2d(Entity *e, App *a) {
	EntityVehicle *data = get_data(e);

	data->can_enter = Vector3Distance(a->player.position, e->position) < 4.0f;

	if (data->can_enter) {
		char *txt = "Press E to enter";
		DrawText(txt, WINDOW_W/2 - MeasureText(txt, 30)/2, WINDOW_H - 100, 30, BLACK);
	
		if (IsKeyPressed(KEY_E)) {
			entity_vehicle_enter(e, a);
		}
	}
}

static void entity_vehicle_enter(Entity *e, App *a) {
	a->cam_owner = e;

	UpdateCamera(&a->cam, CAMERA_THIRD_PERSON);
}

static inline EntityVehicle* get_data(Entity *e) {
	return (EntityVehicle*)(e->data);
}