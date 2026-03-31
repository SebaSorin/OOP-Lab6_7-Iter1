#pragma once
#include "repository.h"


class Service {
private:
	Repository repo;

public:
	Service(Repository& repo);

	const Repository& get_repo() const;

	// returns a vector of strings based on what parameters were invalid
	// if empty => added succesfully
	vector<string> serv_add(const int& id, const string& owner, const double& surface, const string& type);

	// returns a string describing the error when unable to delete
	string serv_delete(const int& id);

	// returns a vector of strings based on what parameters were invalid
	// if empty => added succesfully
	vector<string> serv_update(const int& old_id, const int& new_id, const string& new_owner, const double& new_surface, const string& new_type);
};