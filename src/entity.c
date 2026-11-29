#include "entity.h"

#include <stdlib.h>
#include <stdio.h>

void entity_update(Entity *e, App *a) {
	if (e->vtable->entity_update != NULL)
		e->vtable->entity_update(e, a);
}

void entity_render(Entity *e, App *a) {
	if (e->vtable->entity_render != NULL)
		e->vtable->entity_render(e, a);
}

void entity_render_2d(Entity *e, App *a) {
	if (e->vtable->entity_render_2d != NULL)
		e->vtable->entity_render_2d(e, a);
}

void entity_free_data(Entity *e) {
	if (e->data) free(e->data);
}

void* entity_malloc_data(Entity *e, size_t size) {
	e->data = malloc(size);
	if (!e->data) {
		fprintf(stderr, "Couldn't malloc entity data\n");
		return NULL;
	}
}