#pragma once

#include <godot_cpp/variant/string.hpp>

namespace godot {
class StepfileHeaders {
private:
	String _name;

public:
	const String &name() const {
		return _name;
	}

	// will automatically parse chart headers and fill in their proper values
	bool set_header(String header);
};
} //namespace godot
