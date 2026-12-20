#pragma once

#include "chart.hpp"
#include "measure.hpp"
#include "stepfile_headers.hpp"

#include <godot_cpp/classes/file_access.hpp>

namespace godot {
class Stepfile : public RefCounted {
	GDCLASS(Stepfile, RefCounted)
private:
protected:
	StepfileHeaders header;
	Chart chart;

	static void _bind_methods();
	//void GetMeasuresFromNoteData(std::vector<Measure> &out);

public:
	Stepfile();
	~Stepfile();
	static Ref<Stepfile> GetStepfileFromSmFile(Ref<FileAccess> file);
};
} //namespace godot
