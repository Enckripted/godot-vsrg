#include "stepfile_headers.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

using namespace godot;

void StepfileHeaders::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_name"), &StepfileHeaders::get_name);
	ClassDB::bind_method(D_METHOD("set_header", "header"), &StepfileHeaders::set_header);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "name"), "", "get_name");
}

String StepfileHeaders::get_name() const {
	return _name;
}

bool StepfileHeaders::set_header(String header) {
	auto split = header.split(":");
	auto key = split[0];
	auto val = split[1];

	if (key == String("#TITLE")) {
		_name = val;
	} else {
		return false;
	}
	return true;
}
