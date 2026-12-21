#pragma once

#include <array>

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>
#include <godot_cpp/variant/string.hpp>

#include "note.hpp"

class NoteLine : public godot::RefCounted {
	GDCLASS(NoteLine, godot::RefCounted)
private:
	std::array<Note, 4> _notes;

protected:
	static void _bind_methods();

public:
	static constexpr int NOTE_NONE = 0;
	static constexpr int NOTE_TAP = 1;
	static constexpr int NOTE_HOLD = 2;

	godot::PackedInt32Array get_notes() const;
	auto notes() const {
		return _notes;
	}

	NoteLine() = default;
	NoteLine(godot::String line);
};
