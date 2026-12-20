#include "stepfile.hpp"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void Stepfile::_bind_methods() {
	ClassDB::bind_static_method("Stepfile", D_METHOD("get_stepfile_from_sm_file", "file"), &Stepfile::GetStepfileFromSmFile);
}

Stepfile::Stepfile() {}

Stepfile::~Stepfile() {}

Ref<Stepfile> Stepfile::GetStepfileFromSmFile(Ref<FileAccess> file) {
	auto stepfile = memnew(Stepfile);
	auto sm_file_lines = file->get_as_text().split("\n");
	print_line(sm_file_lines.size());

	for (auto header : sm_file_lines) {
		if (header[0] != '#')
			continue;

		auto key = header.split(":")[0];
		print_line(key);
		if (key == "#NOTES") {
			//TODO: parse notes into measures
			break;
		} else {
			stepfile->header.set_header(header);
		}
	}
	return stepfile;
}
