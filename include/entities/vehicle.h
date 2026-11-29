#pragma once

#include "assets.h"

#include <raylib.h>
#include <stdbool.h>

typedef struct Entity Entity;

typedef struct {
	// TODO: Add rotation to cars.
	// Weigh up whether its best to use Vector3 or Quaternion to store rotation,
	// and how to deal with each one.

	float speed;

	ModelID model;

	bool can_enter;
} EntityVehicle;

bool entity_vehicle_init(Entity *e, Assets *a, Vector3 position);