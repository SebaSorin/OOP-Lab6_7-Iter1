#include "validators.h"
using std::isalpha;

bool Validator::validate_id(const int& id) {
	return 0 < id && id < 1000;
}

bool Validator::validate_owner(const string& owner) {
	if (owner.size() == 0 || owner.size() > 50)
		return false;

	if (owner[0] == ' ')
		return false; // can't start with a space

	bool space_flag = false; // used for checking double spaces
	for (int i = 0; i < owner.size(); i++) {
		if (!isalpha(owner[i]) && owner[i] != '-') {
			if (owner[i] == ' ') {
				if (space_flag)
					return false;
				space_flag = true;
			}
			else
				return false;
		}
		else
			space_flag = false;
	}

	return true;
}

bool Validator::validate_surface(const double& surface) {
	return 50.0 <= surface && surface <= 100.0;
}

bool Validator::validate_type(const string& type) {
	return (type.compare("studio") == 0 ||
		type.compare("standard") == 0 ||
		type.compare("large") == 0);
}