#include "stepfile_headers.hpp"

#include <godot_cpp/variant/packed_string_array.hpp>

using namespace godot;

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
