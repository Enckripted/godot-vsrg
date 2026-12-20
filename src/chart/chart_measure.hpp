#pragma once

#include <vector>

#include "note_line.hpp"

class ChartMeasure {
private:
	std::vector<NoteLine> _note_lines;

public:
	void add_note_line(godot::String line);
};
