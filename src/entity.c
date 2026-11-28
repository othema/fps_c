#include "entity.h"

#include <stdlib.h>

void entity_update(Entity *e, App *a) {
	e->vtable->entity_update(e, a);
}

void entity_render(Entity *e, App *a) {
	e->vtable->entity_render(e, a);
}

void entity_render_2d(Entity *e, App *a) {
	e->vtable->entity_render_2d(e, a);
}

void entity_free_data(Entity *e) {
	if (e->data) free(e->data);
}