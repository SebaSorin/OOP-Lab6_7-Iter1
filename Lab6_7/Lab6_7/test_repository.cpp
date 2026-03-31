#include "repository.h"
#include <assert.h>

void test_repo_add() {
	const Tenant& t = Tenant{ 1, "Gigel", 50, "studio" };
	Repository repo;

	assert(repo.repo_add(t) == 1);
	assert(repo.get_count() == 1);
	assert(repo.repo_find(t.get_id()) != -1);

	assert(repo.repo_add(t) == 0);
}

void test_repo_delete() {
	const Tenant& t1 = Tenant{ 1, "Gigel", 50, "studio" };
	const Tenant& t2 = Tenant{ 2, "Ionel", 80, "standard" };
	Repository repo;

	repo.repo_add(t1);
	repo.repo_add(t2);

	assert(repo.repo_delete(3) == 0);

	assert(repo.repo_delete(t1.get_id()) == 1);
	assert(repo.get_count() == 1);
	assert(repo.repo_find(t1.get_id()) == -1);

	assert(repo.repo_delete(t2.get_id()) == 1);
	assert(repo.get_count() == 0);
	assert(repo.repo_find(t2.get_id()) == -1);

	assert(repo.repo_delete(t2.get_id()) == 0);
}

void test_repo_update() {
	Tenant t = Tenant{ 1, "Gigel", 50, "studio" };
	Repository repo;
	
	assert(repo.repo_update_id(t.get_id(), t.get_id() + 1) == 0);
	assert(repo.repo_update_owner(t.get_id(), t.get_owner() + " Popescu") == 0);
	assert(repo.repo_update_surface(t.get_id(), t.get_surface() + 30) == 0);
	assert(repo.repo_update_type(t.get_id(), "standard") == 0);

	repo.repo_add(t);
	
	assert(repo.repo_update_id(t.get_id(), t.get_id() + 1) == 1);
	assert(repo.get_tenant_list()[0].get_id() == t.get_id() + 1);
	t.set_id(2);

	assert(repo.repo_update_owner(t.get_id(), t.get_owner() + " Popescu") == 1);
	assert(repo.get_tenant_list()[0].get_owner().compare(t.get_owner() + " Popescu") == 0);

	assert(repo.repo_update_surface(t.get_id(), t.get_surface() + 30) == 1);
	assert(repo.get_tenant_list()[0].get_surface() == t.get_surface() + 30);

	assert(repo.repo_update_type(t.get_id(), "standard") == 1);
	assert(repo.get_tenant_list()[0].get_type().compare("standard") == 0);
}

void test_repositoy() {
	test_repo_add();
	//test_repo_delete();
	//test_repo_update();
}