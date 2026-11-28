#pragma once

#include "assets.h"

#include <stdbool.h>

typedef struct Entity Entity;

typedef struct {
	float speed;

	ModelID model;
} EntityVehicle;

bool entity_vehicle_init(Entity *e, Assets *a, Vector3 position);