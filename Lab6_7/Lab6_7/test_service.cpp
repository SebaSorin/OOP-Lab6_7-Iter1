#include "service.h"
#include <assert.h>

void test_serv_add() {
	//Tenant t1 = Tenant{ 1, "Gigel", 50, "studio" };
	//Tenant t2 = Tenant{ 2, "Ionel", 80, "standard" };
	Repository repo;
	Service srv = Service{ repo };

	vector <string> err_lst = srv.serv_add(1, "Gigel", 50, "studio");
	assert(err_lst.size() == 0);
	assert(srv.get_repo().get_count() == 1);
	assert(srv.get_repo().get_tenant_list()[0].get_id() == 1);

	err_lst = srv.serv_add(1, "Gigel", 50, "studio"); // locatar existent
	assert(err_lst.size() == 1);
	assert(err_lst[0].compare("Id existent!") == 0);
	assert(srv.get_repo().get_count() == 1);

	err_lst = srv.serv_add(2, "Ionel", 80, "standard");
	assert(err_lst.size() == 0);
	assert(srv.get_repo().get_count() == 2);
	assert(srv.get_repo().get_tenant_list()[1].get_id() == 2);

	err_lst = srv.serv_add(0, "", 10.10, "penthouse");
	assert(err_lst.size() == 4);
	assert(err_lst[0].compare("Id invalid!") == 0);
	assert(err_lst[1].compare("Proprietar invalid!") == 0);
	assert(err_lst[2].compare("Suprafata invalida!") == 0);
	assert(err_lst[3].compare("Tip invalid!") == 0);
}

void test_serv_delete() {
	const Tenant& t1 = Tenant{ 1, "Gigel", 50, "studio" };
	const Tenant& t2 = Tenant{ 2, "Ionel", 80, "standard" };
	Repository repo;
	Service srv = Service{ repo };

	srv.serv_add(1, "Gigel", 50, "studio");
	srv.serv_add(2, "Ionel", 80, "standard");

	string err_msg = srv.serv_delete(t1.get_id());
	assert(err_msg.compare("") == 0);
	assert(srv.get_repo().get_count() == 1);
	assert(srv.get_repo().get_tenant_list()[0].get_id() == t2.get_id());

	err_msg = srv.serv_delete(t1.get_id()); // already deleted
	assert(err_msg.compare("Id noexistent!") == 0);

	err_msg = srv.serv_delete(0);
	assert(err_msg.compare("Id invalid!") == 0);
	assert(srv.get_repo().get_count() == 1);
	assert(srv.get_repo().get_tenant_list()[0].get_id() == t2.get_id());

	err_msg = srv.serv_delete(t2.get_id());
	assert(err_msg.compare("") == 0);
	assert(srv.get_repo().get_count() == 0);
}

void test_serv_update() {
	Tenant t1 = Tenant{ 1, "Gigel", 50, "studio" };
	Tenant t2 = Tenant{ 2, "Ionel", 80, "standard" };
	Repository repo;
	Service srv = Service{ repo };

	srv.serv_add(1, "Gigel", 50, "studio");

	vector <string> err_lst = srv.serv_update(1, 2, "Ionel", 80, "standard");
	assert(err_lst.size() == 0);
	assert(srv.get_repo().get_count() == 1);
	assert(srv.get_repo().get_tenant_list()[0].get_id() == t2.get_id());
	assert(srv.get_repo().get_tenant_list()[0].get_owner().compare(t2.get_owner()) == 0);
	assert(srv.get_repo().get_tenant_list()[0].get_surface() == t2.get_surface());
	assert(srv.get_repo().get_tenant_list()[0].get_type().compare(t2.get_type()) == 0);

	err_lst = srv.serv_update(1, 2, "Ionel", 80, "standard");
	assert(err_lst[0].compare("Id nonexistent!") == 0);

	err_lst = srv.serv_update(0, -2, "", 10.10, "penthouse");
	assert(err_lst[0].compare("Id vechi invalid!") == 0);
	assert(err_lst[1].compare("Id nou invalid!") == 0);
	assert(err_lst[2].compare("Proprietar invalid!") == 0);
	assert(err_lst[3].compare("Suprafata invalida!") == 0);
	assert(err_lst[4].compare("Tip invalid!") == 0);
}

void test_service() {
	test_serv_add();
	test_serv_delete();
	test_serv_update();
}