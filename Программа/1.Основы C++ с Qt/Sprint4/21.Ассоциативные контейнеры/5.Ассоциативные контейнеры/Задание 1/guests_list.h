#pragma once
#include <set>
#include <string>

class GuestsList {
public:
	GuestsList(std::set<std::string> guests) : guest_names_(guests) {}

	bool CheckGuest(std::string name) {
		return guest_names_.contains(name);
	}
private:
	std::set<std::string> guest_names_;
};