#include "tests.h"
#include "console.h"

void test_all() {
	test_domain();
	test_repositoy();
	test_service();
	test_validators();
}


int main() {
	test_all();

	Repository repo;
	Service serv = Service{ repo };
	Console console = Console{ serv };
	
	console.run();

	return 0;
}