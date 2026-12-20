#pragma once

#include <array>

#include <godot_cpp/variant/string.hpp>

#include "note.hpp"

class NoteLine {
private:
	std::array<Note, 4> _notes;

public:
	auto notes() const {
		return _notes;
	}

	NoteLine(godot::String line);
};
