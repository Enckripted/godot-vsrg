#include "note_line.hpp"
#include "godot_cpp/variant/variant.hpp"

#include <cassert>

NoteLine::NoteLine(godot::String line) {
	ERR_FAIL_COND_MSG(line.length() != 4, godot::vformat("Tried to create NoteLine with %s (len != 4)", line));
	for (int i = 0; i < 4; i++) {
		switch (line[i]) { //mines and stuff use M so we need to convert to enum value
			case '0':
				_notes[i] = Note::None;
			case '1':
				_notes[i] = Note::Tap;
			case '2':
				_notes[i] = Note::Hold;
		}
	}
}
