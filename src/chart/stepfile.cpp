#include "stepfile.hpp"
#include "chart_measure.hpp"
#include "godot_cpp/variant/packed_string_array.hpp"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

namespace {
ChartMeasure extract_measure_data(PackedStringArray::Iterator cur_line) {
	auto measure = ChartMeasure();

	while ((*cur_line)[0] != ',' && (*cur_line)[0] != ';') {
		measure.add_note_line(*cur_line);
		++cur_line;
	}
	return measure;
}

Chart extract_notes_data(PackedStringArray::Iterator cur_line) {
	auto chart = Chart();

	while ((*cur_line)[0] != ';') {
		auto measure = extract_measure_data(cur_line);
		chart.add_measure(measure);
		++cur_line;
	}
	return chart;
}
} //namespace

void Stepfile::_bind_methods() {
	ClassDB::bind_static_method("Stepfile", D_METHOD("get_stepfile_from_sm_file", "file"), &Stepfile::GetStepfileFromSmFile);
}

Stepfile::Stepfile() {}

Stepfile::~Stepfile() {}

Ref<Stepfile> Stepfile::GetStepfileFromSmFile(Ref<FileAccess> file) {
	auto stepfile = memnew(Stepfile);

	auto sm_file_lines = file->get_as_text().split("\n");
	for (int i = 0; i < sm_file_lines.size(); i++) //strip all lines for convenience
		sm_file_lines[i] = sm_file_lines[i].strip_escapes();

	auto cur_line = sm_file_lines.begin();
	while (cur_line != sm_file_lines.end()) {
		if (cur_line->length() == 0 || (*cur_line)[0] != '#') {
			++cur_line;
			continue;
		}

		auto key = cur_line->split(":")[0];
		if (key == "#NOTES") {
			print_line("reading note data");
			for (int i = 0; i < 5; i++) //skip next 5 lines, metadata we don't care about (we assume dance single)
				++cur_line; //also std::advance doesn't work with the godot array iterator

			auto chart = extract_notes_data(cur_line);
			stepfile->_charts.push_back(chart);
			//no need to ++ iterator here as it gets done within function
		} else {
			stepfile->_headers.set_header(*cur_line);
			++cur_line;
		}
	}

	return stepfile;
}
