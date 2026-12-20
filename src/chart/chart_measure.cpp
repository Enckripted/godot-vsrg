#include "chart_measure.hpp"

void ChartMeasure::add_note_line(godot::String line) {
	_note_lines.push_back(NoteLine(line));
}
