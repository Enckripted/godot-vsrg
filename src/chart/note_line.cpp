#include "note_line.hpp"
#include "godot_cpp/variant/variant.hpp"

#include <godot_cpp/core/class_db.hpp>

#include <cassert>

void NoteLine::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("get_notes"), &NoteLine::get_notes);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::PACKED_INT32_ARRAY, "notes"), "", "get_notes");
	BIND_CONSTANT(NOTE_NONE);
	BIND_CONSTANT(NOTE_TAP);
	BIND_CONSTANT(NOTE_HOLD);
}

godot::PackedInt32Array NoteLine::get_notes() const {
	godot::PackedInt32Array result;
	for (Note note : _notes)
		result.append(static_cast<int>(note));
	return result;
}

NoteLine::NoteLine(godot::String line) {
	ERR_FAIL_COND_MSG(line.length() != 4, godot::vformat("Tried to create NoteLine with %s (len != 4)", line));
	for (int i = 0; i < 4; i++) {
		switch (line[i]) { //mines and stuff use M so we need to convert to enum value
			case '0':
				_notes[i] = Note::None;
				break;
			case '1':
				_notes[i] = Note::Tap;
				break;
			case '2':
				_notes[i] = Note::Hold;
				break;
		}
	}
}
