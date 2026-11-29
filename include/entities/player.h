#pragma once

#include <raylib.h>

#define MOVEMENT_ACCEL 60.0f
#define MOVEMENT_DAMPING 12.0f

typedef struct Entity Entity;

typedef struct {
	Vector3 vel;

	float yaw, pitch;
	float max_pitch;
	float mouse_sensitivity;

	float gravity;
	Vector3 hitbox;
} EntityPlayer;

bool entity_player_init(Entity *e, Vector3 position);
