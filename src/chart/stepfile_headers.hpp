#pragma once

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {
class StepfileHeaders : public RefCounted {
	GDCLASS(StepfileHeaders, RefCounted)
private:
	String _name;

protected:
	static void _bind_methods();

public:
	String get_name() const;
	const String &name() const {
		return _name;
	}

	// will automatically parse chart headers and fill in their proper values
	bool set_header(String header);
};
} //namespace godot
