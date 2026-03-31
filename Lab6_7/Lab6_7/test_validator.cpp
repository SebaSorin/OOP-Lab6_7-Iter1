#include "validators.h"
#include "domain.h"
#include <assert.h>

void test_validators() {
	const Tenant& t = Tenant{ 1, "Gigel", 50, "studio" };
	assert(Validator::validate_id(t.get_id()) == 1);
	assert(Validator::validate_owner(t.get_owner()) == 1);
	assert(Validator::validate_surface(t.get_surface()) == 1);
	assert(Validator::validate_type(t.get_type()) == 1);

	assert(Validator::validate_id(-1) == 0);
	assert(Validator::validate_id(0) == 0);
	assert(Validator::validate_id(1000) == 0);

	assert(Validator::validate_owner("") == 0);
	assert(Validator::validate_owner(" ionel") == 0);
	assert(Validator::validate_owner("Ionel  Popescu") == 0); // two spaces
	assert(Validator::validate_owner("Ionel3") == 0);
	assert(Validator::validate_owner("Ionel?") == 0);
	assert(Validator::validate_owner("a..[[;]|") == 0);
	assert(Validator::validate_owner("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa") == 0); // 51 characters

	assert(Validator::validate_owner("Ionel-Marian") == 1);
	assert(Validator::validate_owner("Ionel Popescu") == 1); // one space
	assert(Validator::validate_owner("Ionel al treilea") == 1);
	assert(Validator::validate_owner("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa") == 1); // 50 characters

	assert(Validator::validate_surface(0) == 0);
	assert(Validator::validate_surface(49.9) == 0); // < 50.0
	assert(Validator::validate_surface(110) == 0);
	assert(Validator::validate_surface(-30.0) == 0);

	assert(Validator::validate_surface(50.0) == 1);
	assert(Validator::validate_surface(100.0) == 1);

	assert(Validator::validate_type("large") == 1);
	assert(Validator::validate_type("standard") == 1);
	assert(Validator::validate_type("") == 0);
	assert(Validator::validate_type("penthouse") == 0);
}