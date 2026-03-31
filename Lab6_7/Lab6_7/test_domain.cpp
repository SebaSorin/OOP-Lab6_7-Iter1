#include "domain.h"
#include <assert.h>

void test_getters() {
	const Tenant& t = Tenant{ 1, "Gigel", 50, "studio" };
	assert(t.get_id() == 1);
	assert(t.get_owner().compare("Gigel") == 0);
	assert(t.get_surface() == 50);
	assert(t.get_type().compare("studio") == 0);
}

void test_setters() {
	Tenant t = Tenant{ 1, "Gigel", 50, "studio" };
	t.set_id(2);
	t.set_owner("Ionel");
	t.set_surface(80);
	t.set_type("large");

	assert(t.get_id() == 2);
	assert(t.get_owner().compare("Ionel") == 0);
	assert(t.get_surface() == 80);
	assert(t.get_type().compare("large") == 0);
}


void test_domain() {
	test_getters();
	test_setters();
}