#include "repository.h"


int Repository::get_count() const {
	return (int)(this->tenant_list.size());
}

const vector <Tenant>& Repository::get_tenant_list() const {
	return this->tenant_list;
}

int Repository::repo_find(const int& id) const {
	int sz = get_count();
	for (int i = 0; i < sz; i++) {
		if (get_tenant_list()[i].get_id() == id)
			return i;
	}
	return -1;
}

bool Repository::repo_add(Tenant new_tenant) {
	if (repo_find(new_tenant.get_id()) != -1)
		return false;
	this->tenant_list.push_back(new_tenant);
	return true;
}

bool Repository::repo_delete(const int& id) {
	int sz = get_count();
	for (int i = 0; i < sz; i++) {
		if (tenant_list[i].get_id() == id) {
			for (int j = i + 1; j < sz; j++)
				tenant_list[j - 1] = tenant_list[j];
			tenant_list.pop_back();
			return true;
		}
	}

	return false;
}


bool Repository::repo_update_id(const int& t_id, const int& new_id) {
	int t_ind = repo_find(t_id);
	if (t_ind == -1)
		return false;

	tenant_list[t_ind].set_id(new_id);
	return true;
}

bool Repository::repo_update_owner(const int& t_id, const string& new_owner) {
	int t_ind = repo_find(t_id);
	if (t_ind == -1)
		return false;

	tenant_list[t_ind].set_owner(new_owner);
	return true;
}

bool Repository::repo_update_surface(const int& t_id, const double& new_surface) {
	int t_ind = repo_find(t_id);
	if (t_ind == -1)
		return false;

	tenant_list[t_ind].set_surface(new_surface);
	return true;
}

bool Repository::repo_update_type(const int& t_id, const string& new_type) {
	int t_ind = repo_find(t_id);
	if (t_ind == -1)
		return false;

	tenant_list[t_ind].set_type(new_type);
	return true;
}

