#pragma once

#include "app.h"

#include <raylib.h>

typedef enum {
	ENTITY_VEHICLE
} EntityType;

typedef struct Entity Entity;

typedef struct {
	void (*entity_update)(Entity*, App*);

	void (*entity_render)(Entity*, App*);
	void (*entity_render_2d)(Entity*, App*);
} EntityVTable;

typedef struct Entity {
	Vector3 position;
	Vector3 size;

	EntityType type;

	void *data;
	const EntityVTable *vtable;
} Entity;

void entity_update(Entity *e, App *a);

void entity_render(Entity *e, App *a);
void entity_render_2d(Entity *e, App *a);

void entity_free_data(Entity *e);
