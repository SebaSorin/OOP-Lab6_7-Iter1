#include "domain.h"
#include <string>
#include <iostream>
using std::string;
using std::cout;

Tenant::Tenant(const int& id, const string& owner, const double& surface, const string& type) : 
	id{ id }, owner_name{ owner }, surface{ surface }, apartment_type{ type } {
}

Tenant::Tenant(const Tenant& obj):
	id{ obj.id }, owner_name{ obj.owner_name }, surface{ obj.surface }, apartment_type{ obj.apartment_type } {
	cout << "Copy construstor called on: " << obj.id << "\n";
}

// Getters
int Tenant::get_id() const {
	return this->id;
}

const string& Tenant::get_owner() const {
	return this->owner_name;
}

double Tenant::get_surface() const {
	return this->surface;
}

const string& Tenant::get_type() const {
	return this->apartment_type;
}


// Setters

void Tenant::set_id(const int& new_id) {
	this->id = new_id;
}

void Tenant::set_owner(const string& new_owner) {
	this->owner_name = new_owner;
}

void Tenant::set_surface(const double& new_surface) {
	this->surface = new_surface;
}

void Tenant::set_type(const string& new_type) {
	this->apartment_type = new_type;
}
