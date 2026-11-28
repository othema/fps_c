#include "entities/vehicle.h"
#include "assets.h"
#include "entity.h"


// TODO: Learn forward declaration
#include "app.h"

#include <raymath.h>
#include <stdlib.h>
#include <stdio.h>
#include <raylib.h>
#include <stdlib.h>

static inline EntityVehicle* get_data(Entity *e);

void entity_vehicle_update(Entity *e, App *a);
void entity_vehicle_render(Entity *e, App *a);
void entity_vehicle_render_2d(Entity *e, App *a);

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
	e->data = malloc(sizeof(EntityVehicle));
	if (!e->data) {
		fprintf(stderr, "Couldn't malloc vehicle");
		return false;
	}

	EntityVehicle *data = get_data(e);

	data->speed = 1;
	data->model = assets_pick(a, POOL_CAR, 0);

	return true;
}

void entity_vehicle_update(Entity *e, App *a) {
	e->position.z += get_data(e)->speed * GetFrameTime();
}

void entity_vehicle_render(Entity *e, App *a) {
	DrawModel(
		*assets_get_model(&a->assets, get_data(e)->model),
		e->position,
		1.7,
		WHITE
	);
}

void entity_vehicle_render_2d(Entity *e, App *a) {
	if (Vector3Distance(a->fpc.cam.position, e->position) < 20.0f) {
		DrawText("Press E to enter", 50, 50, 30, BLACK);
	}
}

static inline EntityVehicle* get_data(Entity *e) {
	return (EntityVehicle*)(e->data);
}