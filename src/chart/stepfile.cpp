#include "stepfile.hpp"
#include "chart_measure.hpp"
#include "godot_cpp/variant/packed_string_array.hpp"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void Stepfile::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_headers"), &Stepfile::get_headers);
	ClassDB::bind_method(D_METHOD("get_charts"), &Stepfile::get_charts);
	ClassDB::bind_method(D_METHOD("get_bpms"), &Stepfile::get_bpms);
	ClassDB::bind_method(D_METHOD("set_bpms", "bpms"), &Stepfile::set_bpms);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "headers"), "", "get_headers");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "charts"), "", "get_charts");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "bpms"), "set_bpms", "get_bpms");
	ClassDB::bind_static_method("Stepfile", D_METHOD("get_stepfile_from_sm_file", "file"), &Stepfile::GetStepfileFromSmFile);
}

namespace {
Ref<ChartMeasure> extract_measure_data(PackedStringArray::Iterator cur_line) {
	auto measure = memnew(ChartMeasure);

	while ((*cur_line)[0] != ',' && (*cur_line)[0] != ';') {
		measure->add_note_line(*cur_line);
		++cur_line;
	}
	return measure;
}

Ref<Chart> extract_notes_data(PackedStringArray::Iterator cur_line) {
	auto chart = memnew(Chart);

	while ((*cur_line)[0] != ';') {
		auto measure = extract_measure_data(cur_line);
		chart->add_measure(measure);
		++cur_line;
	}
	return chart;
}
} //namespace

Ref<StepfileHeaders> Stepfile::get_headers() const {
	return _headers;
}

Array Stepfile::get_charts() const {
	Array result;
	for (const Ref<Chart> &chart : _charts)
		result.append(chart);
	return result;
}

String Stepfile::get_bpms() const {
	return _bpms;
}

void Stepfile::set_bpms(String bpms) {
	_bpms = bpms;
	for (const Ref<Chart> &chart : _charts)
		chart->parse_bpm_changes(_bpms);
}

Stepfile::Stepfile() {
	_headers = memnew(StepfileHeaders);
}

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
			for (int i = 0; i < 6; i++) //skip next 6 lines, metadata we don't care about (we assume dance single)
				++cur_line;

			auto chart = extract_notes_data(cur_line);
			chart->parse_bpm_changes(stepfile->_bpms);
			stepfile->_charts.push_back(chart);
			//no need to ++ iterator here as it gets done within function
		} else if (key == "#BPMS") {
			print_line("reading bpms");
			auto parts = cur_line->split(":");
			if (parts.size() == 2)
				stepfile->set_bpms(parts[1]);
			++cur_line;
		} else {
			stepfile->_headers->set_header(*cur_line);
			++cur_line;
		}
	}

	return stepfile;
}
