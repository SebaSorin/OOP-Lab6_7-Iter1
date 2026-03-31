#include "console.h"
#include <iostream>
using std::cin;
using std::cout;
using std::getline;

Console::Console(Service& serv) : serv{ serv } {
}

void Console::print_main_menu() const {
	cout << "Alegeti una dintre optiuni:\n";
	cout << "1. Adauga locatar\n";
	cout << "2. Sterge locatar\n";
	cout << "3. Modifica date locatar\n";
	cout << "10. Afiseaza toti locatarii\n";
	cout << "0. Exit\n";
}

void Console::print_all_tenants() const {
	for (int i = 0; i < serv.get_repo().get_count(); i++) {
		cout << "id: " << serv.get_repo().get_tenant_list()[i].get_id() << "  |  ";
		cout << "prop: " << serv.get_repo().get_tenant_list()[i].get_owner() << "  |  ";
		cout << "sup: " << serv.get_repo().get_tenant_list()[i].get_surface() << "  |  ";
		cout << "tip: " << serv.get_repo().get_tenant_list()[i].get_type() << "\n";
	}
}


void Console::add_default_tenants() {
	serv.serv_add(1, "Gigel", 50, "studio");
	serv.serv_add(2, "Ionel", 80, "standard");
	serv.serv_add(3, "Pedro", 100, "large");
}

bool Console::read_integer(int& number, const string& message) const{
	cout << message;
	if (cin >> number) {
		cin.ignore(1000, '\n');
		return true;
	}
	cin.clear();
	cin.ignore(1000, '\n');
	return false;
}

bool Console::read_double(double& number, const string& message) const{
	cout << message;
	if (cin >> number) {
		cin.ignore(1000, '\n');
		return true;
	}
	cin.clear();
	cin.ignore(1000, '\n');
	return false;
}

bool Console::read_string(string& str, const string& message) const{
	cout << message;
	if (getline(cin, str))
		return true;
	return false;
}

void Console::add_ui() {
	int id;
	string owner;
	double surface;
	string type;

	if (!read_integer(id, "id: ")) {
		cout << "Id invalid!\n";
		return;
	}
	
	if (!read_string(owner, "proprietar: ")) {
		cout << "Proprietar invalid!\n";
		return;
	}

	if (!read_double(surface, "suprafata: ")) {
		cout << "Suprafata invalida!\n";
		return;
	}

	if (!read_string(type, "tip (studio, standard, large): ")) {
		cout << "Tip invalid!\n";
		return;
	}

	vector <string> error_list = serv.serv_add(id, owner, surface, type);
	if (error_list.size() == 0) {
		cout << "Locatar adaugat cu succes!\n";
		return;
	}

	for (int i = 0; i < error_list.size(); i++)
		cout << error_list[i] << "\n";
}

void Console::delete_ui() {
	int id;

	if (!read_integer(id, "id: ")) {
		cout << "Id invalid!\n";
		return;
	}

	string error_message = serv.serv_delete(id);
	if (error_message.compare("") == 0) {
		cout << "Locatar sters cu succes!\n";
		return;
	}
	cout << error_message << "\n";
}

void Console::update_ui() {
	int old_id;
	int new_id;
	string new_owner;
	double new_surface;
	string new_type;

	if (!read_integer(old_id, "id curent: ")) {
		cout << "Id invalid!\n";
		return;
	}

	if (!read_integer(new_id, "id nou: ")) {
		cout << "Id invalid!\n";
		return;
	}

	if (!read_string(new_owner, "proprietar nou: ")) {
		cout << "Proprietar invalid!\n";
		return;
	}

	if (!read_double(new_surface, "suprafata noua: ")) {
		cout << "Suprafata invalida!\n";
		return;
	}

	if (!read_string(new_type, "tip (studio, standard, large) nou: ")) {
		cout << "Tip invalid!\n";
		return;
	}

	vector <string> error_list = serv.serv_update(old_id, new_id, new_owner, new_surface, new_type);
	if (error_list.size() == 0) {
		cout << "Date locatar modificate cu succes!\n";
		return;
	}

	for (int i = 0; i < error_list.size(); i++)
		cout << error_list[i] << "\n";
}

void Console::run() {
	add_default_tenants();
	while (true) {
		print_main_menu();
		int option;
		if (read_integer(option, ">>>")) {
			switch (option) {
			case 0:
				return;
			case 10:
				print_all_tenants();
				break;
			case 1:
				add_ui();
				break;
			case 2:
				delete_ui();
				break;
			case 3:
				update_ui();
				break;
			default:
				cout << "Optiune invalida!\n";
			}
		}
		else
			cout << "Optiune invalida! Introduceti un numar.\n";



		cout << "\n\n";
	}
}