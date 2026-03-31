#include "service.h"
#include "validators.h"


Service::Service(Repository& repo): repo { repo }{
}

const Repository& Service::get_repo() const {
	return repo;
}

vector<string> Service::serv_add(const int& id, const string& owner, const double& surface, const string& type) {
	vector <string> error_list;
	if (!Validator::validate_id(id))
		error_list.push_back("Id invalid!");

	if (!Validator::validate_owner(owner))
		error_list.push_back("Proprietar invalid!");

	if (!Validator::validate_surface(surface))
		error_list.push_back("Suprafata invalida!");

	if (!Validator::validate_type(type))
		error_list.push_back("Tip invalid!");

	if (error_list.size() != 0)
		return error_list;

	if (!repo.repo_add(Tenant{ id, owner, surface, type }))
		error_list.push_back("Id existent!");
	return error_list;	
}


string Service::serv_delete(const int& id) {
	if (Validator::validate_id(id) == false)
		return "Id invalid!";
	
	if (repo.repo_delete(id))
		return "";
	return "Id noexistent!";
}

vector<string> Service::serv_update(const int& old_id, const int& new_id, const string& new_owner, const double& new_surface, const string& new_type) {
	vector <string> error_list;
	if (!Validator::validate_id(old_id))
		error_list.push_back("Id vechi invalid!");

	if (!Validator::validate_id(new_id))
		error_list.push_back("Id nou invalid!");

	if (!Validator::validate_owner(new_owner))
		error_list.push_back("Proprietar invalid!");

	if (!Validator::validate_surface(new_surface))
		error_list.push_back("Suprafata invalida!");

	if (!Validator::validate_type(new_type))
		error_list.push_back("Tip invalid!");

	if (error_list.size() != 0)
		return error_list;

	if (!repo.repo_update_id(old_id, new_id)) {
		error_list.push_back("Id nonexistent!");
		return error_list;
	}
	
	repo.repo_update_owner(new_id, new_owner);
	repo.repo_update_surface(new_id, new_surface);
	repo.repo_update_type(new_id, new_type);
	return error_list;
}