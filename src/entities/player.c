#include "entity.h"
#include "entities/player.h"

#include "app.h"

#include <math.h>
#include <raylib.h>
#include <raymath.h>

static void entity_player_update(Entity *e, App *a);

static void fpc_move(Entity *e, Camera3D *cam);
static void fpc_rotate(Entity *e, Camera3D *cam);

static void fpc_move_xz(Entity *e, float *dt);
static void fpc_move_y(Entity *e, float *dt);

static inline float get_feet_height(Entity *e);
static inline EntityPlayer* get_data(Entity *e);

static const EntityVTable ENTITY_VTABLE_PLAYER = {
	.entity_update = entity_player_update,
	.entity_render = NULL,
	.entity_render_2d = NULL
};

#define DIR_UP (Vector3){ 0, 1, 0 }

bool entity_player_init(Entity *e, Vector3 position) {
	// Entity config
	e->position = position;
	e->size = (Vector3){ 1, 2, 1 };
	e->type = ENTITY_PLAYER;
	e->vtable = &ENTITY_VTABLE_PLAYER;

	// Player-specific
	EntityPlayer *data = entity_malloc_data(e, sizeof(EntityPlayer));
	if (data == NULL) return false;

	data->vel = (Vector3) { 0 };

	data->yaw = 0;
	data->pitch = 0;

	data->mouse_sensitivity = 0.003f;
	data->max_pitch = 89.0f * DEG2RAD;

	data->hitbox = (Vector3){ 1, 2, 1 };
	data->gravity = 12.8f;

	return true;
}

static void entity_player_update(Entity *e, App *a) {
	fpc_move(e, &a->cam);
	fpc_rotate(e, &a->cam);
}

static void fpc_move(Entity *e, Camera3D *cam) {
	float dt = GetFrameTime();

	fpc_move_xz(e, &dt);
	fpc_move_y(e ,&dt);

	cam->position = e->position;
}

static void fpc_move_xz(Entity *e, float *dt) {
	EntityPlayer *data = get_data(e);

	// Update position
	e->position.x += data->vel.x * *dt;
	e->position.z += data->vel.z * *dt;

	Vector2 inp = {0};

	if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) inp.y -= 1;
	if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) inp.y += 1;
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) inp.x -= 1;
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) inp.x += 1;

	// Prevent diagonal movement being faster
	if (Vector2LengthSqr(inp) > 0.0f) {
		inp = Vector2Normalize(inp);
	}

	Vector3 move_forward = { sinf(data->yaw), 0.0f, cosf(data->yaw) };
	Vector3 move_right = Vector3Normalize(Vector3CrossProduct(move_forward, DIR_UP));
	Vector3 wish_dir = Vector3Add(
		Vector3Scale(move_forward, -inp.y),
		Vector3Scale(move_right, inp.x)
	);

	data->vel.x += wish_dir.x * MOVEMENT_ACCEL * *dt;
	data->vel.z += wish_dir.z * MOVEMENT_ACCEL * *dt;

	float decay = expf(-MOVEMENT_DAMPING * *dt);
	data->vel.x *= decay;
	data->vel.z *= decay;

}

static void fpc_move_y(Entity *e, float *dt) {
	EntityPlayer *data = get_data(e);

	// Update position
	e->position.y += data->vel.y * *dt;

	// char floor_height = get_map_height(fpc, map);
	char floor_height = 0;

	// Apply gravity
	if (get_feet_height(e) > floor_height) {  // -0 being floor height
		data->vel.y -= data->gravity * *dt;
	} else {
		// Assume player grounded

		data->vel.y = 0;
		e->position.y = floor_height + e->size.y;

		if (IsKeyPressed(KEY_SPACE)) {
			data->vel.y = 6;
		}
	}
}

static void fpc_rotate(Entity *e, Camera3D *cam) {
	EntityPlayer *data = get_data(e);

	Vector2 delta = GetMouseDelta();
	data->yaw -= delta.x * data->mouse_sensitivity;
	data->pitch -= delta.y * data->mouse_sensitivity;
	data->pitch = Clamp(data->pitch, -data->max_pitch, data->max_pitch);

	Vector3 forward = {
		cosf(data->pitch) * sinf(data->yaw),
		sinf(data->pitch),
		cosf(data->pitch) * cosf(data->yaw)
	};
	forward = Vector3Normalize(forward);

	cam->target = Vector3Add(cam->position, forward);
}

static inline float get_feet_height(Entity *e) {
	return e->position.y - e->size.y;
}

static inline EntityPlayer* get_data(Entity *e) {
	return (EntityPlayer*)(e->data);
}