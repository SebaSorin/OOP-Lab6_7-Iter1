#pragma once
#include <string>
using std::string;

class Tenant {
private:
	int id;
	string owner_name;
	double surface;	// square meters
	string apartment_type;

public:
	Tenant(const int& id, const string& owner, const double& surface, const string& type);

	Tenant(const Tenant& obj);

	// GETTERS
	int get_id() const;

	const string& get_owner() const;

	double get_surface() const;

	const string& get_type() const;

	// SETTERS
	void set_id(const int& new_id);

	void set_owner(const string& new_owner);

	void set_surface(const double& new_surface);

	void set_type(const string& new_type);
};