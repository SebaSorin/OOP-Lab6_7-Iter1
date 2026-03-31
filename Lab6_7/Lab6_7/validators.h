#pragma once
#include <string>
using std::string;

class Validator {
public:
	// 0 < id < 1000
	static bool validate_id(const int& id);

	// owner only contains letters, spaces and hyphens
	// 0 < owner.size() <= 50
	static bool validate_owner(const string& owner);

	// 50.0 <= surface <= 100.0
	static bool validate_surface(const double& surface);

	// can only be one of these:
	// - studio
	// - standard 
	// - large
	static bool validate_type(const string& type);
};
