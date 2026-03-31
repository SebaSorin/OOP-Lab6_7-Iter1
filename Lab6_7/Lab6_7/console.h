#pragma once

#include "service.h"

class Console {
private:
	Service serv;

public:
	Console(Service& serv);

	void print_main_menu() const;

	void print_all_tenants() const;

	void add_default_tenants();

	void run();

	bool read_integer(int& number, const string& message) const;

	bool read_double(double& number, const string& message) const;

	bool read_string(string& str, const string& message) const;

	void add_ui();

	void delete_ui();

	void update_ui();
};