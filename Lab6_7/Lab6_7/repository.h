#pragma once

#include "domain.h"
#include <vector>
using std::vector;

class Repository {
private:
	vector <Tenant> tenant_list;

public:
	// returns the number of tenants currently in the list
	int get_count() const;

	const vector <Tenant>& get_tenant_list() const;

	int repo_find(const int& id) const;

	bool repo_add(Tenant new_tenant);

	bool repo_delete(const int& id);

	bool repo_update_id(const int& t_id, const int& new_id);

	bool repo_update_owner(const int& t_id, const string& new_owner);

	bool repo_update_surface(const int& t_id, const double& new_surface);

	bool repo_update_type(const int& t_id, const string& new_id);
};